/*	File: Edge.java
	An Edge is the intersection of a polygon with a display scan line.
		id:	a unique ID for this polygon/edge
 		x1, z1:	left-most intersection (and height) of polygon with scan line
		x2, z2:	right-most
 		dz:	the Z-X slope of the edge (z2 -z1)/(x2 - x1)
*/

package goms;

public class Edge extends Object
{
	public Object	id;
	public double	x1, z1,
					x2, z2,
					dz;
}
