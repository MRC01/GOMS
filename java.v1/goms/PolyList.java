/*	File: PolyList.java
	A list of polygons - typically, an entire picture
*/

package goms;

import java.io.*;
import java.util.*;

public class PolyList extends LinkedList<PointList>
{
	// Create and return a PolyList from the given file
	public static PolyList fromFile(String fName) throws IOException
	{
		PolyList	rc = null;

		try(Scanner f = new Scanner(new File(fName)))
		{
			String		tok;
			PointList	pol;

			pol = null;
			rc = new PolyList();
			while(f.hasNext())
			{
				tok = f.next();
				//MRC:Debug
				//System.out.printf("tok: %s\n", tok);
				if("POLYGON".equals(tok))
				{
					if(pol != null)
						rc.add(pol);
					// start a new polygon (PointList)
					pol = new PointList();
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
