/*	File: CameraDef.java
	The definition of a camera: postion, center of attention, etc.
	Everything is in world coordinates.
	The default constructor gives a typical oblique view.
*/
package goms;

public class CameraDef extends Object
{
	public Vector	cpos, catt;
	public double	fov, npd, fpd;

	public CameraDef()
	{
		init(2.0, 1.0, 10.0
				, 0.0, 0.0, 0.0
				, 75.0, 1.0, 20.0);
	}
	public void init(double cpx, double cpy, double cpz
			, double catx, double caty, double catz
			, double fdeg, double n, double d
		)
	{
		init(new Vector(cpx, cpy, cpz)
				, new Vector(catx, caty, catz)
				, fdeg, n, d
			);
	}
	public void init(Vector cp, Vector cat, double fdeg, double n, double d)
	{
		cpos = cp;
		catt = cat;
		fov = fdeg * Math.PI / 180.0;
		npd = n;
		fpd = d;
	}
}
