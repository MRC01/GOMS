/*	File: PolyList.java
	A list of polygons - typically, an entire picture
*/

package goms;

import java.io.*;
import java.util.*;

public class PolyList extends LinkedList<PointList>
{
	// Write this PolyList to a file
	public void writeFile(String fName) throws IOException
	{
		try(PrintStream f = new PrintStream(new File(fName)))
		{
			Iterator<PointList>	itPic;
			Iterator<Vector>	itPol;
			PointList	pol;
			Vector		vec;

			itPic = this.iterator();
			while(itPic.hasNext())
			{
				pol = itPic.next();
				itPol = pol.iterator();
				if(itPol.hasNext())
				{
					f.printf("POLYGON");
					while(itPol.hasNext())
					{
						vec = itPol.next();
						// Don't write the 4th component; it's only used for computation
						f.printf(" %e %e %e", vec.v[0], vec.v[1], vec.v[2]);
					}
					f.printf("\n");
				}
			}
		}
	}

	// Create and return a PolyList from the given file
	public static PolyList readFile(String fName) throws IOException
	{
		PolyList	rc = null;

		try(Scanner f = new Scanner(new File(fName)))
		{
			String		tok;
			PointList	pol;
			int			id;

			id = 0;
			pol = null;
			rc = new PolyList();
			rc.resetExtents();
			while(f.hasNext())
			{
				tok = f.next();
				//MRC:Debug
				//System.out.printf("tok: %s\n", tok);
				if("POLYGON".equals(tok))
				{
					id++;
					if(pol != null)
						rc.add(pol);
					// start a new polygon (PointList)
					pol = new PointList();
					pol.setID(Integer.valueOf(id));
				}
				else
				{
					double	x, y, z;
					x = Double.valueOf(tok);
					y = f.nextDouble();
					z = f.nextDouble();
					// add a new point (Vector) to the polygon
					pol.add(new Vector(x, y, z));
					// Update the max extents of the picture as we go
					rc.setExtentPoint(x, y, z);
				}
			}
			// Reached end of file; add the last polygon (if there is one).
			if((pol != null) && (!pol.isEmpty()))
				rc.add(pol);
			if(id == 0)
			{
				// No data loaded - throw an error
				throw new IOException("Polygon file had no data");
			}
		}
		return rc;
	}

	/*	Scan all points in the picure and (re)set the extents
		Note: this is expensive, and not needed if it was loaded from a file,
			unless it was transformed.
		Also, the extents don't often need to be set.
	*/
	public void setExtents()
	{
		Iterator<PointList>	it1;
		Iterator<Vector>	it2;
		PointList	pl;
		Vector		p;

		resetExtents();
		it1 = iterator();
		while(it1.hasNext())
		{
			pl = it1.next();
			it2 = pl.iterator();
			while(it2.hasNext())
			{
				p = it2.next();
				setExtentPoint(p.v[0], p.v[1], p.v[2]);
			}
		}
	}

	protected void setExtentPoint(double x, double y, double z)
	{
		if(x < minX)
			minX = x;
		else if(x > maxX)
			maxX = x;
		if(y < minY)
			minY = y;
		else if(y > maxY)
			maxY = y;
		if(z < minZ)
			minZ = z;
		else if(z > maxZ)
			maxZ = z;
	}

	protected void resetExtents()
	{
		minX = Double.MAX_VALUE;
		minY = Double.MAX_VALUE;
		minZ = Double.MAX_VALUE;
		maxX = -Double.MAX_VALUE;
		maxY = -Double.MAX_VALUE;
		maxZ = -Double.MAX_VALUE;
	}

	// The max extents of the picture, useful for scaling & coloring
	public double	minX, minY, minZ,
					maxX, maxY, maxZ;
}
