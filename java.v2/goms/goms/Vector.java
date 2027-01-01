/*	File: Vector.java
	Handles vector operations for GOMS.
	Each instance can be a vector, or just a point.
*/

package goms;

public class Vector extends Object
{
	public Vector()
	{
		super();
		init(0.0, 0.0, 0.0);
	}

	public Vector(double x, double y, double z)
	{
		super();
		init(x, y, z);
	}

	protected void init(double x, double y, double z)
	{
		v = new double[4];
		v[0] = x;
		v[1] = y;
		v[2] = z;
		v[3] = 1.0;
	}

	public static Vector zero()
	{
		return vecZero;
	}

	// Return a new vector that is the difference between the given vectors
	public static Vector diff(Vector v1, Vector v2)
	{
		Vector	rc = new Vector();
		int		i;
		for(i = 0; i < 4; i++)
			rc.v[i] = v1.v[i] - v2.v[i];
		return rc;
	}

	public void assign(Vector vSrc)
	{
		int		i;

		for(i = 0; i < 4; i++)
			v[i] = vSrc.v[i];
	}

	/* Multiplies this vector by a matrix
		Returns the result as a new vector.
	*/
	public Vector mult(Matrix m)
	{
		Vector	rc;

		rc = new Vector();
		mult(m, rc);
		return rc;
	}

	/*	Multiplies this vector by a matrix, puts the result into vOut.
		No new Vector is created.
	*/
	public void mult(Matrix m, Vector vOut)
	{
		int		i;
		for (i=0; i<4; i++)
			vOut.v[i] = v[0]*m.m[0][i]
					+ v[1]*m.m[1][i]
					+ v[2]*m.m[2][i]
					+ v[3]*m.m[3][i];
		for (i=0; i<4; i++)
			vOut.v[i] = vOut.v[i]/vOut.v[3];
	}

	public double dotProd(Vector v2)
	{
		return (v[0]*v2.v[0] + v[1]*v2.v[1] + v[2]*v2.v[2]);
	}

	public double norm()
	{
		return Math.sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
	}

	public double v[];

	protected static final Vector vecZero = new Vector();
}
