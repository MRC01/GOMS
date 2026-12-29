/*	File: view_dyn.java
	Applies the camera transforamtion to a picture, without clipping.
	Read-only, does not modify the picture.
	Shows the picture and allows user to view interactively.
*/

package goms.view_dyn;

import java.util.Iterator;
import java.awt.Color;
import javax.swing.*;

import goms.*;

class view_dyn extends Object
{
	public static void main(String args[]) throws Exception
	{
		view_dyn	me;

		if (args.length < 1) {
			System.out.println("VIEW_DYN filename {camera center field near far}");
			System.out.println("\tfilename is the name of the file to be transformed");
			System.out.println("\tcamera: position of the camera (3 coordinates)");
			System.out.println("\tcenter: center of attention (3 coordinates)");
			System.out.println("\tfield: field of view (in degrees)");
			System.out.println("\tnear: distance to the near plane");
			System.out.println("\tfar: distance to the far plane");
			System.exit(1);
		}
		if ((args.length != 1) && (args.length != 10)) {
			System.out.println("Incorrect # of arguments.");
			System.exit(1);
		}
		me = new view_dyn();
		me.run(args);
	}

	Vector	cpos = new Vector(1.0, 1.0, 10.0),
			catt = new Vector(0.0, 0.0, 0.0),
			pos0 = new Vector(0.0, 0.0, 0.0),
			xAxis = new Vector(10.0, 0.0, 0.0),
			yAxis = new Vector(0.0, 10.0, 0.0),
			zAxis = new Vector(0.0, 0.0, 10.0);
	double	fov = 75.0*Math.PI/180.0,
			npd = 1.0,
			fpd = 20,
			sx, sy, xe, ye, W_Sxrat, W_Syrat;
	int		Sxsize, Sysize;
	Matrix		viewTForm;
	PolyList	pollSrc, pollView;
	JFrame		f;
	GrPanel		gr;

	/*	Build camera transformation matrix
		for the given camera position settings
	*/
	Matrix buildCamera(Vector cpos, Vector catt, double fov, double npd, double fpd)
	{
		double	theta, phi;
		Vector	DirView;
		Matrix	m[];
		int		i;

		m = new Matrix[6];
		DirView = Vector.diff(catt, cpos);

		// First, the 3-axis translation
		m[0] = Matrix.create(Matrix.TForm.XT, -cpos.v[0]);
		m[1] = Matrix.create(Matrix.TForm.YT, -cpos.v[1]);
		m[2] = Matrix.create(Matrix.TForm.ZT, -cpos.v[2]);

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
		m[5].m[0][0] = m[5].m[1][1] = 1.0 / Math.tan(fov/2.0);
		m[5].m[2][2] = (fpd + npd) / (fpd - npd);
		m[5].m[3][2] = 2.0 * fpd * npd / (fpd - npd);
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
	PolyList applyViewMatrix(Matrix viewTform, PolyList polyListSrc) {
		PolyList	rc;
		PointList	polSrc, polTgt;
		Iterator<PointList>	itPol;
		Iterator<Vector>	itPoint;

		rc = new PolyList();
		// For each polygon in the source
		itPol = polyListSrc.iterator();
		while(itPol.hasNext())
		{
			polTgt = new PointList();
			polSrc = itPol.next();
			polTgt.setColor(polSrc.getColor());
			// For each point in the source polygon
			itPoint = polSrc.iterator();
			while(itPoint.hasNext())
			{
				// Add the transformed point to the target
				polTgt.add(itPoint.next().mult(viewTForm));
			}
			rc.add(polTgt);
		}
		return rc;
	}

	/*	Convert world coordinates to screen
		This also means inverting the Y-coordinates
	*/
	void drawLine(GrPanel gr, Vector wp1, Vector wp2, Color c) {
		Vector	sp1, sp2;

		sp1 = new Vector();
		sp2 = new Vector();
		sp1.v[0] = (wp1.v[0]-sx) * W_Sxrat;
		sp2.v[0] = (wp2.v[0]-sx) * W_Sxrat;
		sp1.v[1] = (sy-wp1.v[1]) * W_Syrat + Sysize;
		sp2.v[1] = (sy-wp2.v[1]) * W_Syrat + Sysize;
		gr.drawLine(sp1, sp2, c);
	}

	/*	Draw the given PolyList
	*/
	void draw(GrPanel gr, PolyList pollView)
	{
		Color		c;
		Vector		vec, Wvold, Wfv;
		PointList	pol;
		Iterator<PointList>	itPoly;
		Iterator<Vector>	itPoint;

		Wfv = new Vector();
		Wvold = new Vector();
		// Iterate through the polygons
		itPoly = pollView.iterator();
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
					drawLine(gr, Wvold, vec, c);
					Wvold.assign(vec);
				}
				drawLine(gr, Wvold, Wfv, c);
			}
		}
	}

	protected void printCamera()
	{
		System.out.printf("Camera: %.2f,%.2f,%.2f; Center: %.2f,%.2f,%.2f; fov: %.1f\n\r"
				, cpos.v[0], cpos.v[1], cpos.v[2]
				, catt.v[0], catt.v[1], catt.v[2]
				, fov*180.0/Math.PI);
	}

	/*	Create a polygon consisting of the line defined by points a1 & a2.
	 	Add it to the given PolyList.
	*/
	public void addAxisLine(PolyList pl, Vector a1, Vector a2, Color c)
	{
		PointList	p = new PointList();
		p.add(a1);
		p.add(a2);
		p.setColor(c);
		pl.add(p);
	}

	public void run(String args[]) throws Exception
	{
		int		ch, i;
		double	xInc,yInc,zInc,fovInc,
				asp_ratio;

		// Read the picture
		pollSrc = PolyList.readFile(args[0]);
		if(pollSrc.isEmpty()) {
			System.out.printf("Can't read file %s\n",args[0]);
			System.exit(1);
		}
		// Add X, Y, Z axes to the picture
		addAxisLine(pollSrc, pos0, xAxis, Color.RED);
		addAxisLine(pollSrc, pos0, yAxis, Color.GREEN);
		addAxisLine(pollSrc, pos0, zAxis, Color.BLUE);

		if(args.length > 3)
		{
			for(i=1; i<4; i++)
				cpos.v[i] = Double.valueOf(args[i]);
		}
		if(args.length > 6)
		{
			for(i=4; i<7; i++)
				catt.v[i] = Double.valueOf(args[i]);
		}
		if(args.length > 7)
			fov = Double.valueOf(args[7])*Math.PI/180.0;
		if(args.length > 8)
			npd = Double.valueOf(args[8]);
		if(args.length > 9)
		{
			fpd = Double.valueOf(args[9]);
			if(fpd <= npd)
			{
				System.out.println("Depth of field must greater than zero");
				System.exit(1);
			}
		}
		Sxsize = GrPanel.DEFAULT_WIDTH;
		Sysize = GrPanel.DEFAULT_HEIGHT;
		asp_ratio = (double)Sxsize / (double)Sysize;
		sx = -asp_ratio;
		xe = asp_ratio;
		sy = -1.0;
		ye = 1.0;
		xInc = (xe-sx)/20.0;
		yInc = (ye-sy)/20.0;
		zInc = yInc;
		fovInc = Math.PI/180.0;
		W_Sxrat = (double)Sxsize/(double)(xe-sx);
		W_Syrat = (double)Sysize/(double)(ye-sy);
		// Initialize the graphics screen
		f = new JFrame("GOMS view_dyn");
		f.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
		f.setSize(Sxsize, Sysize);
		gr = new GrPanel();
		gr.init(Sxsize, Sysize);
		f.add(gr);
		f.pack();
		f.setVisible(true);

		ch = 0;
		while(Character.toUpperCase(ch) != 'Q')
		{
			// Compute the view transform
			viewTForm = buildCamera(cpos, catt, fov, npd, fpd);
			// Apply it to the source to create the view
			pollView = applyViewMatrix(viewTForm, pollSrc);

			// Draw and show the view
			gr.clearScreen();
			draw(gr, pollView);
			gr.swapBuf();
			gr.showPanel();

			// Get user input (move, zoom, etc.)
			ch = System.in.read();
			switch(ch)
			{
			case 'h': cpos.v[0] -= xInc; break;
			case 'H': cpos.v[0] -= xInc*10.0; break;
			case 'l': cpos.v[0] += xInc; break;
			case 'L': cpos.v[0] += xInc*10.0; break;
			case 'j': cpos.v[1] -= yInc; break;
			case 'J': cpos.v[1] -= yInc*10.0; break;
			case 'k': cpos.v[1] += yInc; break;
			case 'K': cpos.v[1] += yInc*10.0; break;
			case 'u': cpos.v[2] += zInc; break;
			case 'U': cpos.v[2] += zInc*10.0; break;
			case 'm': cpos.v[2] -= zInc; break;
			case 'M': cpos.v[2] -= zInc*10.0; break;
			case 'w': fov += fovInc; break;
			case 'n': fov -= fovInc; break;
			case 'f': pollView.writeFile("viewTmp.p"); break;
			case '?': printCamera(); break;
			}
		}
		// Close the JFrame
		f.dispose();
	}
}