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

	public void setColor(Color c) { itsColor = c; }
	public Color getColor() { return itsColor; }

	public void setID(Object o) { itsID = o; }
	public Object getID() { return itsID; }

	protected Color	itsColor;
	protected Object itsID;
}
