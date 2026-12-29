/*	File: rem_hid.java
	Removes hidden lines from a polygon file (picture).
	Input is a picture that has been view-transformed:
	assumes camera is at +infinity on Z axis, looking toward origin.
*/

package goms.remhid;

import java.util.Iterator;
import java.awt.Color;
import javax.swing.*;

import goms.*;

class remhid extends Object
{
	public static void main (String args[]) throws Exception
	{
		remhid	me;

		if(args.length < 1 || args.length > 2) {
			System.out.println("Use: remhid VIEW_FILE [-v]");
			System.out.println("\tremoves hidden lines from VIEW_FILE");
			System.out.println("\t-v: view while drawing");
			System.exit(1);
		}
		me = new remhid();
		me.run(args);
	}

	protected void run(String args[]) throws Exception
	{
		int				oldx;
		boolean			verbMode;
		PolyList		pollSrc;
		Iterator<Edge>	itEl;
		Edge			e, oldEdge, newEdge;
		double			xW, yW;

		// Read the picture
		pollSrc = PolyList.readFile(args[0]);
		if(pollSrc.isEmpty())
		{
			System.out.printf("Can't read file %s\n",args[0]);
			System.exit(1);
		}
		setZScaleColor(pollSrc);
		verbMode = args.length > 1;

		// Initialize the graphics
		SetWorldScreenRatios();
		f = new JFrame("GOMS remhid");
		f.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
		f.setSize(sXmax, sYmax);
		gr = new GrPanel();
		// Single-buffered so we can see results as it draws.
		gr.init(sXmax, sYmax, false);
		f.add(gr);
		f.pack();
		f.setVisible(true);

		// Draw the picture
		for(y = 0; y < sYmax; y++) {
			yW = StoWy(y);
			edgeSL = buildEL(yW, pollSrc);
			if(!edgeSL.isEmpty()) {
				oldx = 0;
				oldEdge = null;
				edgeAct = new EdgeList();
				for(x = 0; x < sXmax; x++) {
					xW = StoWx(x);
					// add to Active, all edges that this X point has reached
					itEl = edgeSL.values().iterator();
					while(itEl.hasNext())
					{
						e = itEl.next();
						if((e.x1 <= xW) && (!edgeAct.containsKey(e.id)))
							edgeAct.put(e.id, e);
					}
					// remove all edges this X point has passed
					itEl = edgeAct.values().iterator();
					while(itEl.hasNext())
					{
						e = itEl.next();
						if(e.x2 < xW)
						{
							// remove from edgeAct using this iterator,
							// to avoid concurrent modification exception
							itEl.remove();
							// also remove from edgeSL
							edgeSL.remove(e.id);
						}
					}
					// Now edgeAct has all active edges
					newEdge = findClosest(edgeAct, xW);
					if(!matchID(newEdge, oldEdge))
					{
						if(oldEdge != null)
						{
							int	shade = zToColor((oldEdge.z1 + oldEdge.z2) / 2.0);
							Color c = new Color(shade, shade, shade);
							gr.drawLine(oldx, y, x-1, y, c);
						}
						if(newEdge != null)
							oldx = x+1;
						oldEdge = newEdge;
					}
				}
			}
			if(verbMode) gr.showPanel();
		}
		if(!verbMode) gr.showPanel();
		// Done; wait for user keyboard entry
		System.in.read();
		f.dispose();
	}

	int			x, y,
				sXmax, sYmax,
				sXhalf, sYhalf;
	double		S_Wxrat, S_Wyrat,
				W_Sxrat, W_Syrat,
				zColorScaleMult, zColorScalePlus,
				asp_ratio;
	EdgeList	edgeSL, edgeAct;
	JFrame		f;
	GrPanel		gr;

	/*	Returns the ID of the polygon in the given EdgeList,
		closest to the observer (maximal Z value for the current X coordinate).
	*/
	protected Edge findClosest(EdgeList el, double xW)
	{
		double	Zmax = -Double.MAX_VALUE,
				z;
		Edge	rc = null;
		Iterator<Edge>	itEl;
		Edge			e;

		itEl = el.values().iterator();
		while(itEl.hasNext())
		{
			e = itEl.next();
			z = e.z1 + (e.dz * (xW - e.x1));
			if(z > Zmax)
			{
				Zmax = z;
				rc = e;
			}
		}
		return rc;
	}

	/*	Create & return an EdgeList containing intersections of each polygon in the picture,
		with the scan line plane defined by the Y coord.
		Each polygon has 0 or 2 points that intersect the plane.
			If it intersects, there must be 2 points - an edge.
		In extremely rare cases, a single point might intersect.
			This is handled by creating an edge with identical left & right points
			and a dz of zero.
	*/
	protected EdgeList buildEL(double yW, PolyList poll)
	{
		EdgeList	rc;
		PointList	pol;
		Iterator<PointList>	itPoll;
		Iterator<Vector>	itPnt;


		Vector	v = new Vector(0.0, 1.0, 0.0),
				p = new Vector(0.0, yW, 0.0),
				FirstV,
				t1, t2, iSecPts;
		int		iSecIdx;
		Object	pol_id;

		rc = new EdgeList();
		iSecPts = new Vector();
		itPoll = poll.iterator();
		while(itPoll.hasNext())
		{
			iSecIdx = 0;
			iSecPts.assign(Vector.zero());
			pol = itPoll.next();
			pol_id = pol.getID();
			itPnt = pol.iterator();
			if(itPnt.hasNext())
			{
				t1 = itPnt.next();
				FirstV = t1;
				while(itPnt.hasNext())
				{
					t2 = itPnt.next();
					iSecIdx += chk_seg(t1, t2, v, p, iSecPts, iSecIdx);
					t1 = t2;
				}
				// check the last segment of the polygon
				iSecIdx += chk_seg(t1, FirstV, v, p, iSecPts, iSecIdx);
				if(iSecIdx > 0)
					flush_pol(rc, pol_id, iSecPts, iSecIdx);
			}
		}
		return rc;
	}

	/*	Check whether the segment between t1 & t2 crosses the Y plane of the scan line.
		If it does, compute the intersection points (an edge) and packs it into iSecPts.
		Each edge:
		ID:		of polygon (unique within picture)
		x1, z1:	leftmost point
		x2, z2:	rightmost point
		dz: 	Z-X slope of the intersecting edge
		It packs into either
		the first 2, or last 2, coords of iSecPts.
		Returns 0 if no intersection, otherwise 2.
		This return value can be used as the index into iSecPts for the next call.
	*/
	protected int chk_seg(Vector t1, Vector t2, Vector v, Vector p,
				Vector iSecPts, int iSecIdx)
	{
		Vector	w1, w2;
		double	d1, d2, i_loc;

		if((t1.v[1] - p.v[1]) * (t2.v[1] - p.v[1]) < 0.0)
		{
			if(iSecIdx > 2)
			{
				System.err.printf("Error:chk_seg iSecIdx=%d; too many edges.\n\r", iSecIdx);
				return 0;
			}
			// Compute X & Z coords of intersection
			w1 = Vector.diff(t1, p);
			w2 = Vector.diff(t2, p);
			d1 = v.dotProd(w1);
			d2 = v.dotProd(w2);
			i_loc = Math.abs(d1 / (d1 - d2));
			// X coord of intersection
			iSecPts.v[iSecIdx] = t1.v[0] + i_loc * (t2.v[0] - t1.v[0]);
			// Z coord of intersection
			iSecPts.v[iSecIdx+1] = t1.v[2] + i_loc * (t2.v[2] - t1.v[2]);
			return 2;
		}
		else return 0;
	}

	/*	Add the given intersection points to the edgelist.
		There are always either 1 or 2 points, each having 2 coordinates,
		so iSecIdx must be either 2 or 4.
	*/
	protected void flush_pol(EdgeList el, Object pol_id, Vector iSecPts, int iSecIdx)
	{
		Edge	e = new Edge();
		int		idx;

		e.id = pol_id;
		if(iSecIdx == 2)
		{
			e.x1 = e.x2 = iSecPts.v[0];
			e.z1 = e.z2 = iSecPts.v[1];
			e.dz = 0.0;
		}
		else if(iSecIdx == 4)
		{
			// The intersection point having min X coord goes first
			if(iSecPts.v[0] < iSecPts.v[2])
				idx = 0;
			else
				idx = 2;
			e.x1 = iSecPts.v[idx];
			e.z1 = iSecPts.v[idx + 1];
			e.x2 = iSecPts.v[2 - idx];
			e.z2 = iSecPts.v[3 - idx];
			e.dz = (e.z2 - e.z1) / (e.x2 - e.x1);
		}
		el.put(e.id, e);
	}

	protected void SetWorldScreenRatios()
	{
		sXmax = GrPanel.DEFAULT_WIDTH;
		sYmax = GrPanel.DEFAULT_HEIGHT;
		asp_ratio = (double)sXmax / (double)sYmax;
		sXhalf = sXmax / 2;
		sYhalf = sYmax / 2;
		S_Wyrat = 2.0 / sYmax;
		W_Syrat = sYmax / 2.0;
		S_Wxrat = asp_ratio / (double)sXhalf;
		W_Sxrat = (double)sXhalf / asp_ratio;
	}

	protected double StoWx(int x)
	{
		return (double)(x - sXhalf) * S_Wxrat;
	}
	protected double StoWy(int y)
	{
		return (double)(sYhalf - y) * S_Wyrat;
	}
	protected double WtoSx(double x)
	{
		return (x + asp_ratio) * W_Sxrat;
	}
	protected double WtoSy(double y)
	{
		return (1.0 - y) * W_Syrat;
	}

	// Return a color shade for the given z value
	protected int zToColor(double z)
	{
		return (int)((z + zColorScalePlus) * zColorScaleMult + 63);
	}

	// Set the scale factors for color to represent the Z axis
	protected void setZScaleColor(PolyList poll)
	{
		zColorScaleMult = (192.0 / (poll.maxZ - poll.minZ));
		zColorScalePlus = -poll.minZ;
	}

	// null-safe match edges by ID
	protected boolean matchID(Edge e1, Edge e2)
	{
		if(e1 == null)
			return e2 == null;
		if(e1.id == null)
			return e2.id == null;
		if(e2 == null)
			return false;
		return e1.id.equals(e2.id);
	}
}
