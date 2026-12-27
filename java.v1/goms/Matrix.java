/*	File: Matrix.java
	Handles matrix operations for GOMS
*/

package goms;

public class Matrix extends Object
{
	// Types of matrix transformations
	static public enum TForm
	{
		XT ("X Translate"),
		YT ("Y Translate"),
		ZT ("Z Translate"),
		XS ("X Scale"),
		YS ("Y Scale"),
		ZS ("Z Scale"),
		US ("U Scale"),
		XD ("X Rot Degrees"),
		YD ("Y Rot Degrees"),
		ZD ("Z Rot Degrees"),
		XR ("X Rot Radians"),
		YR ("Y Rot Radians"),
		ZR ("Z Rot Radians"),
		ID ("Identity");
		public final String	itsName;
		TForm(String nam)
		{
			itsName = nam;
		}
	}

	public Matrix()
	{
		super();
		m = new double[4][4];
	}

	// Fills the given matrix with zeroes
	public void setZero()
	{
		int	c,d;
		for(c=0; c<4; c++)
			for (d=0; d<4; d++)
				m[c][d] = 0.0;
	}

	/* Multiply this matrix by m2 & return the result.
		The result is a newly created matrix.
		Safe to call as: m2 = m1.Mult(m2);
	 */
	public Matrix mult(Matrix m2)
	{
		Matrix	rc;

		rc = new Matrix();
		mult(m2, rc);
		return rc;
	}

	/*	Multiply this matrix by m2, put the results into Mout.
		No new matrix is created.
	*/
	public void mult(Matrix m2, Matrix mOut)
	{
		int		i, j;

		for (i=0; i<4; i++)
			for (j=0; j<4; j++)
				mOut.m[i][j] = m[i][0]*m2.m[0][j] +
						m[i][1]*m2.m[1][j] +
						m[i][2]*m2.m[2][j] +
						m[i][3]*m2.m[3][j];
	}

	/*	Given a type and parameter
		creates & returns the corresponding matrix
		For the "Identity" type, the parameter is optional (default 1.0).
	*/
	public static Matrix create(TForm type)
	{
		return create(type, 1.0);
	}
	public static Matrix create(TForm type, double parm)
	{
		Matrix	rc;

		rc = new Matrix();
		rc.setZero();
		rc.m[3][3] = 1.0;

		switch(type)
		{
		case TForm.XT:
			rc.m[3][0] = parm;
			rc.m[0][0] = rc.m[1][1] = rc.m[2][2] = 1.0;
			break;
		case TForm.YT:
			rc.m[3][1] = parm;
			rc.m[0][0] = rc.m[1][1] = rc.m[2][2] = 1.0;
			break;
		case TForm.ZT:
			rc.m[3][2] = parm;
			rc.m[0][0] = rc.m[1][1] = rc.m[2][2] = 1.0;
			break;
		case TForm.XS:
			rc.m[0][0] = parm;
			rc.m[1][1] = rc.m[2][2] = 1.0;
			break;
		case TForm.YS:
			rc.m[1][1] = parm;
			rc.m[0][0] = rc.m[2][2] = 1.0;
			break;
		case TForm.ZS:
			rc.m[2][2] = parm;
			rc.m[0][0] = rc.m[1][1] = 1.0;
			break;
		case TForm.US:
			rc.m[0][0] = rc.m[1][1] = rc.m[2][2] = parm;
			break;
		case TForm.XD:
			parm *= PI_180;
		case TForm.XR:
			rc.m[0][0] = 1.0;
			rc.m[1][1] = rc.m[2][2] = Math.cos(parm);
			rc.m[1][2] = Math.sin(parm);
			rc.m[2][1] = -rc.m[1][2];
			break;
		case TForm.YD:
			parm *= PI_180;
		case TForm.YR:
			rc.m[1][1] = 1.0;
			rc.m[0][0] = rc.m[2][2] = Math.cos(parm);
			rc.m[2][0] = Math.sin(parm);
			rc.m[0][2] = -rc.m[2][0];
			break;
		case TForm.ZD:
			parm *= PI_180;
		case TForm.ZR:
			rc.m[2][2] = 1.0;
			rc.m[0][0] = rc.m[1][1] = Math.cos(parm);
			rc.m[0][1] = Math.sin(parm);
			rc.m[1][0] = -rc.m[0][1];
			break;
		case TForm.ID:
			rc.m[0][0] = rc.m[1][1] = rc.m[2][2] = rc.m[3][3] = parm;
			break;
		}
		return rc;
	 }

	protected static final double
		PI_180 = Math.PI / 180.0;

	public double m[][];
}
