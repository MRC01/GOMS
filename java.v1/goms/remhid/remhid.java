/*	File: rem_hid.java
	Removes hidden lines from a polygon file (picture).
	Input is a picture that has been view-transformed:
	assumes camera is at +infinity on Z axis, looking toward origin,
	X and Y both range -1 to +1

	This can be run from the command-line
	It can also be run from another program by calling
		rh = remhid.create(PolyList, ScreenWorld)
	Then you can call run() as many times as you want,
	updating ScreenWorld in between to get different views of the picture.
*/

package goms.remhid;

import java.util.Iterator;
import javax.swing.*;

import goms.*;

public class remhid extends Object
{
	public static void main(String args[]) throws Exception
	{
		remhid	me;

		if(args.length < 1 || args.length > 2) {
			System.out.println("Use: remhid VIEW_FILE [THREADS]\r");
			System.out.println("\tremoves hidden lines from VIEW_FILE\r");
			System.out.println("\tTHREADS: number of threads; optional, default is half the cores\r");
			System.exit(1);
		}
		me = new remhid();
		me.init(args);
		me.run();
		// Done; wait for user keyboard entry
		System.in.read();
		me.f.dispose();
	}

	protected void init(String args[]) throws Exception
	{
		// Read the picture
		pollSrc = PolyList.readFile(args[0]);
		if(pollSrc.isEmpty())
		{
			System.out.printf("Can't read file %s\n\r",args[0]);
			System.exit(1);
		}
		if(args.length == 2)
			tCount = Integer.valueOf(args[1]);
		else
			tCount = 0;
		setZScaleColor(pollSrc);

		// Initialize the graphics
		sw = new ScreenWorld(GrPanel.DEFAULT_WIDTH, GrPanel.DEFAULT_HEIGHT);
		init(pollSrc, sw, tCount);
	}

	public static remhid create(PolyList pl, ScreenWorld s)
	{
		return create(pl, s, 0);
	}

	public static remhid create(PolyList pl, ScreenWorld s, int t)
	{
		remhid	me;

		me = new remhid();
		me.init(pl, s, t);
		return me;
	}

	protected void init(PolyList pl, ScreenWorld s, int t)
	{
		int		i,
				row, rowBlock;

		sw = s;
		if(t < 1)
			tCount = Runtime.getRuntime().availableProcessors() / 2;
		else
			tCount = t;
		f = new JFrame("GOMS remhid");
		f.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
		f.setSize(sw.sXsize, sw.sYsize);
		gr = new GrPanel();
		gr.init(sw.sXsize, sw.sYsize);
		f.add(gr);
		f.pack();
		f.setVisible(true);

		// Set up the worker threads
		worker = new RHWorker[tCount];
		rowBlock = sw.sYsize / tCount;
		for(i = 0; i < tCount; i++)
		{
			worker[i] = new RHWorker();
			worker[i].pan = gr;
			worker[i].rh = this;
			row = rowBlock * i;
			worker[i].yStart = row;
			if(i == tCount - 1)
			{
				/* The last thread goes to the end of the screen,
				 * so it has a few extra rows if screen size is not an exact multiple of thread count.
				*/
				worker[i].yEnd = sw.sYsize;
			}
			else
				worker[i].yEnd = row + rowBlock;
		}
		set(pl, sw);
	}

	public void set(PolyList pl, ScreenWorld s)
	{
		sw = s;
		pollSrc = pl;
		pollSrc.setExtents();
		setZScaleColor(pollSrc);
	}

	public void close()
	{
		f.dispose();
	}

	public void run()
	{
		int		i;

		gr.clearScreen();
		/*	Run the threads & wait for them to finish
			The main code is in class RHWorker (q.v.).
		*/
		try
		{
			for(i = 0; i < tCount; i++)
				worker[i].start();
			for(i = 0; i < tCount; i++)
				worker[i].join();
		}
		catch(Exception e)
		{
			e.printStackTrace();
		}
		// Show the image the threads created
		gr.swapBuf();
		gr.showPanel();
	}

	int			tCount;
	double		zColorScaleMult, zColorScalePlus;
	ScreenWorld	sw;
	PolyList	pollSrc;
	RHWorker	worker[];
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
			pol = itPoll.next();
			pol_id = pol.getID();
			if(pol_id.hashCode() == 0)
				// polygons having ID 0 should be skipped
				continue;
			iSecIdx = 0;
			iSecPts.assign(Vector.zero());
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
			if(d1 != d2)
				i_loc = Math.abs(d1 / (d1 - d2));
			else
				i_loc = Double.MAX_VALUE;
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
			if(e.x1 == e.x2)
				if(e.z2 < e.z1)
						e.dz = -Double.MAX_VALUE;
					else
						e.dz = Double.MAX_VALUE;
			else
				e.dz = (e.z2 - e.z1) / (e.x2 - e.x1);
		}
		el.put(e.id, e);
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
