/*	File: ScreenWorld.java
	This class manages coordinates for the Screen and the World,
	and conversions back and forth between them.
*/

package goms;

public class ScreenWorld extends Object
{
	public final int DEFAULT_WIDTH = 1200,
					DEFAULT_HEIGHT = 1000;
	public int		sXstart, sXend, sYstart, sYend,
					sXsize, sYsize;
	public double	wXstart, wXend, wYstart, wYend,
					wXsize, wYsize,
					W_Sxrat, W_Syrat, S_Wxrat, S_Wyrat, aspRatio;

	/*	Given screen size, create everything from basic assumptions:
		Screen coordinates start at zero, which is the upper left.
		Compute aspect ratio AR based on screen sizes.
		World coordinates:
			Y runs -1 to 1
			X runs -AR to +AR
		Note that X axis increases from left to right in both screen & world.
		But Y axis direction is reversed between screen & world.
	*/
	public ScreenWorld()
	{
		super();
		init(DEFAULT_WIDTH, DEFAULT_HEIGHT);
	}
	public ScreenWorld(int sX, int sY)
	{
		super();
		init(sX, sY);
	}
	public ScreenWorld(int sX1, int sX2, int sY1, int sY2,
			double wX1, double wX2, double wY1, double wY2)
	{
		super();
		init(sX1, sX2, sY1, sY2, wX1, wX2, wY1, wY2);
	}

	public void init(int sX, int sY)
	{
		aspRatio = (double)sX / (double)sY;
		init(0, sX, 0, sY, -aspRatio, aspRatio, -1.0, 1.0);
	}
	public void init(int sX1, int sX2, int sY1, int sY2,
			double wX1, double wX2, double wY1, double wY2)
	{
		sXstart = sX1;
		sXend = sX2;
		sYstart = sY1;
		sYend = sY2;
		wXstart = wX1;
		wXend = wX2;
		wYstart = wY1;
		wYend = wY2;

		sXsize = sXend - sXstart;
		sYsize = sYend - sYstart;
		wXsize = wXend - wXstart;
		wYsize = wYend - wYstart;

		aspRatio = wXsize / wYsize;
		W_Sxrat = (double)sXsize / wXsize;
		W_Syrat = (double)sYsize / wYsize;
		S_Wxrat = wXsize / (double)sXsize;
		S_Wyrat = wYsize / (double)sYsize;
	}
	/*	Return a screen version of the given world vector.
		Only the X & Y coords are used; the rest ignored.
	*/
	public Vector StoWvec(Vector v)
	{
		Vector	rc = new Vector();
		rc.v[0] = StoWx((int)(v.v[0] + 0.5));
		rc.v[1] = StoWy((int)(v.v[1] + 0.5));
		return rc;
	}

	/*	Return a world version of the given screen vector.
		Only the X & Y coords are used; the rest ignored.
	*/
	public Vector WtoSvec(Vector v)
	{
		Vector	rc = new Vector();
		rc.v[0] = WtoSx(v.v[0]);
		rc.v[1] = WtoSy(v.v[1]);
		return rc;
	}

	public double StoWx(int x)
	{
		return (double)(x - sXstart) * S_Wxrat + wXstart;
	}

	public double StoWy(int y)
	{
		return (double)(sYstart - y) * S_Wyrat + wYend;
	}

	public int WtoSx(double x)
	{
		return (int)((x - wXstart) * W_Sxrat + 0.5) + sXstart;
	}

	public int WtoSy(double y)
	{
		return (int)((wYstart - y) * W_Syrat + 0.5) + sYend;
	}
}
