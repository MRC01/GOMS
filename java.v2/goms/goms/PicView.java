/*	File: PicView.java

	Has a Picture (PolyList), a Camera definition (CameraDef), and a graphics panel (GrPanel).

	Creates and displays a view of the picture as seen from the given camara def.
	This is non-destructive - it keeps two pictures: one original, the other transformed.
	Thus it can move around by calling "updateCam()" and "draw()".

	Main public methods:
		create()/init() - initialize it
		draw() - draw it
		resized() - notify it that the screen size changed
		updateCam() - give it a new (different) Camera definition

	Note on resizing: always ensure its GrPanel is updated BEFORE this PicView is updated.
*/
package goms;

import java.util.Iterator;
import java.awt.Color;

public class PicView extends Object
{
	boolean		itsAddAxis;
	CameraDef	itsCam;
	Matrix		itsViewTform;
	PolyList	itsPollSrc, itsPollView;
	Vector		itsOrigin = new Vector(0.0, 0.0, 0.0),
				itsXaxis = new Vector(10.0, 0.0, 0.0),
				itsYaxis = new Vector(0.0, 10.0, 0.0),
				itsZaxis = new Vector(0.0, 0.0, 10.0);
	GrPanel		itsGP;

	public PicView()
	{
		itsAddAxis = true;
	}

	public static PicView create(GrPanel gr, PolyList poll)
	{
		return create(gr, poll, null);
	}
	public static PicView create(GrPanel gr, PolyList poll, CameraDef c)
	{
		PicView		rc;
		rc = new PicView();
		rc.init(gr, poll, c);
		return rc;
	}

	public void init(GrPanel gr, PolyList poll)
	{
		init(gr, poll, null);
	}
	public void init(GrPanel gr, PolyList poll, CameraDef c)
	{
		itsPollSrc = poll;
		itsGP = gr;
		itsGP.setPicView(this);
		if(itsAddAxis)
		{
			// Add X, Y, Z axes to the picture
			addAxisLine(itsPollSrc, itsOrigin, itsXaxis, Color.RED);
			addAxisLine(itsPollSrc, itsOrigin, itsYaxis, Color.GREEN);
			addAxisLine(itsPollSrc, itsOrigin, itsZaxis, Color.BLUE);
		}
		updateCam(c);
	}

	public void updateCam(CameraDef c)
	{
		itsCam = (c == null ? new CameraDef() : c);
		// Compute the view transform
		itsViewTform = buildCamTform();
		// Apply it to the source to create the view
		itsPollView = applyCamTform();
	}

	/*	The screen was resized.
		The graphics panel is already notified and ready,
		so tell this picture to redraw.
	*/
	public void resized()
	{
		draw();
	}

	public void draw()
	{
		// Draw and show the view
		itsGP.clearScreen();
		drawPic();
		itsGP.swapBuf();
		itsGP.showPanel();
	}

	/*	Build camera transformation matrix
		for the given camera position settings
	*/
	protected Matrix buildCamTform()
	{
		double	theta, phi;
		Vector	DirView;
		Matrix	m[];
		int		i;

		m = new Matrix[6];
		DirView = Vector.diff(itsCam.catt, itsCam.cpos);

		// First, the 3-axis translation
		m[0] = Matrix.create(Matrix.TForm.XT, -itsCam.cpos.v[0]);
		m[1] = Matrix.create(Matrix.TForm.YT, -itsCam.cpos.v[1]);
		m[2] = Matrix.create(Matrix.TForm.ZT, -itsCam.cpos.v[2]);

		// Next, the 2 rotations
		if(DirView.v[0] == 0.0 && DirView.v[2] == 0.0)
		{
			phi = (DirView.v[1] > 0.0 ? 90.0 : -90.0);
			m[3] = Matrix.create(Matrix.TForm.ID);
			m[4] = Matrix.create(Matrix.TForm.XD, -phi);
		}
		else
		{
			phi = Math.atan(DirView.v[1] /
				Math.sqrt(Math.pow(DirView.v[0],2.0) + Math.pow(DirView.v[2],2.0)));
			if(DirView.v[2] == 0.0)
			{
				theta = (DirView.v[0] > 0.0 ? 90.0 : -90.0);
				m[3] = Matrix.create(Matrix.TForm.YD, theta);
				m[4] = Matrix.create(Matrix.TForm.XR, -phi);
			}
			else
			{
				theta = Math.atan(DirView.v[0] / DirView.v[2]);
				if(DirView.v[2] > 0.0)
					m[3] = Matrix.create(Matrix.TForm.YR, -theta+Math.PI);
				else
					m[3] = Matrix.create(Matrix.TForm.YR, -theta);
				m[4] = Matrix.create(Matrix.TForm.XR, -phi);
			}
		}

		// Last, apply perspective
		m[5] = new Matrix();
		m[5].m[0][0] = m[5].m[1][1] = 1.0 / Math.tan(itsCam.fov/2.0);
		m[5].m[2][2] = (itsCam.fpd + itsCam.npd) / (itsCam.fpd - itsCam.npd);
		m[5].m[3][2] = 2.0 * itsCam.fpd * itsCam.npd / (itsCam.fpd - itsCam.npd);
		m[5].m[2][3] = -1.0;

		/*	Multiply them all together in sequence
			to create a single matrix that applies them all
		*/
		for (i = 0; i < 5; i++)
			m[i+1] = m[i].mult(m[i+1]);
		return m[5];
	}

	/*	Apply camera transform to all polygons in the PolyList,
		return the transformed PolyList.
	*/
	protected PolyList applyCamTform() {
		PolyList	rc;
		PointList	polSrc, polTgt;
		Iterator<PointList>	itPol;
		Iterator<Vector>	itPoint;

		rc = new PolyList();
		// For each polygon in the source
		itPol = itsPollSrc.iterator();
		while(itPol.hasNext())
		{
			polTgt = new PointList();
			polSrc = itPol.next();
			polTgt.setColor(polSrc.getColor());
			polTgt.setID(polSrc.getID());
			// For each point in the source polygon
			itPoint = polSrc.iterator();
			while(itPoint.hasNext())
			{
				// Add the transformed point to the target
				polTgt.add(itPoint.next().mult(itsViewTform));
			}
			rc.add(polTgt);
		}
		return rc;
	}

	/*	Draw the given PolyList
	*/
	protected void drawPic()
	{
		Color		c;
		Vector		vec, Wvold, Wfv;
		PointList	pol;
		Iterator<PointList>	itPoly;
		Iterator<Vector>	itPoint;

		Wfv = new Vector();
		Wvold = new Vector();
		// Iterate through the polygons
		itPoly = itsPollView.iterator();
		while(itPoly.hasNext())
		{
			pol = itPoly.next();
			c = pol.getColor();
			// Iterate through the points/vectors in this polygon
			itPoint = pol.iterator();
			if(itPoint.hasNext())
			{
				// remember the first point/vector
				vec = itPoint.next();
				Wfv.assign(vec);
				Wvold.assign(vec);
				// iterate through the rest
				while(itPoint.hasNext()) {
					vec = itPoint.next();
					itsGP.drawLineWC(Wvold, vec, c);
					Wvold.assign(vec);
				}
				itsGP.drawLineWC(Wvold, Wfv, c);
			}
		}
	}

	protected void printCamera()
	{
		System.out.printf("Camera: %.2f,%.2f,%.2f; Center: %.2f,%.2f,%.2f; fov: %.1f\n\r"
				, itsCam.cpos.v[0], itsCam.cpos.v[1], itsCam.cpos.v[2]
				, itsCam.catt.v[0], itsCam.catt.v[1], itsCam.catt.v[2]
				, itsCam.fov*180.0/Math.PI);
	}

	/*	Create a polygon consisting of the line defined by points a1 & a2.
	 	Add it to the given PolyList.
	*/
	protected void addAxisLine(PolyList pl, Vector a1, Vector a2, Color c)
	{
		PointList	p = new PointList();
		p.add(a1);
		p.add(a2);
		p.setColor(c);
		// Give axis lines ID 0 to indicate they're not part of the picture
		p.setID(Integer.valueOf(0));
		pl.add(p);
	}
}