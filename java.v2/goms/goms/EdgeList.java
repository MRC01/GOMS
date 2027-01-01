/*	File: EdgeList.java
	A list of Edges (q.v.)
	Requirements:
		All operations must be fast (amortized constant time)
		add, delete (by ID), find (by ID)

	Java's LinkedHashMap is ideal for this.

 	CAVEATS: If the clipping point on the scan line lies in the plane
 		of any polygon in the picture, this program will crash!
*/

package goms;

import java.util.*;
import java.awt.Color;

public class EdgeList extends LinkedHashMap<Object,Edge>
{
}
