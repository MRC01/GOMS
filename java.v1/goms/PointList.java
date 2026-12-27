/*	File: PointList.java
	A list of points - typically, a polygon
*/

package goms;

import java.util.*;
import java.awt.Color;

public class PointList extends LinkedList<Vector>
{
	public PointList()
	{
		itsColor = Color.LIGHT_GRAY;
	}

	public void setColor(Color c)
	{
		//MRC:debug
		//System.out.printf("pointlist color: %s\n", c.toString());
		itsColor = c;
	}
	public Color getColor() { return itsColor; }

	protected Color	itsColor;
}
