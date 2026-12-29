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
					// add a new point (Vector) to the polygon
					pol.add(new Vector(
							Double.valueOf(tok)
							, f.nextDouble()
							, f.nextDouble()
							)
						);
				}
			}
			// Reached end of file; add the last polygon (if there is one).
			if((pol != null) && (!pol.isEmpty()))
				rc.add(pol);
		}
		return rc;
	}
}
