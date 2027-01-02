/*	File: PicView.java

	Has a Picture (PolyList) and a graphics panel (GrPanel).

	Creates and displays a view of its picture.

	Main public methods:
		create()/init() - initialize it
		draw() - draw it
		resized() - notify it that the screen size changed
*/
package goms.tools;

import java.util.Iterator;
import java.awt.Color;

import goms.*;

public class PicView extends Object
{
	PolyList	itsPic;
	GrPanel		itsGP;

	public PicView()
	{
	}

	public static PicView create(GrPanel gr, PolyList poll)
	{
		PicView		rc;
		rc = new PicView();
		rc.init(gr, poll);
		return rc;
	}

	public void init(GrPanel gr, PolyList poll)
	{
		itsPic = poll;
		itsGP = gr;
		itsGP.setPicView(this);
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
		itPoly = itsPic.iterator();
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
}