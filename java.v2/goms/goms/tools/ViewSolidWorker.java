/*	File: RHWorker.java
	The main loop for hidden line removal.
	Launched by class remhid.
*/

package goms.tools;

import java.util.Iterator;
import java.awt.Color;

import goms.*;

public class ViewSolidWorker
{
	public PicViewSolid	par;
	public int		yStart, yEnd;
	VSThread		myThread;

	public void start() throws Exception
	{
		myThread = new VSThread();
		myThread.w = this;
		myThread.start();
	}

	public void join() throws Exception
	{
		myThread.join();
	}

	protected class VSThread extends Thread
	{
		ViewSolidWorker	w;

		public void run()
		{
			int			x, y, oldx,
						shade;
			double		xW, yW;
			EdgeList	edgeSL, edgeAct;
			Edge		e, oldEdge, newEdge;
			Iterator<Edge>	itEl;

			// Draw the picture
			for(y = w.yStart; y < w.yEnd; y++)
			{
				yW = w.par.itsGP.itsSize.StoWy(y);
				edgeSL = w.par.buildEL(yW, w.par.itsPic);
				if(!edgeSL.isEmpty())
				{
					oldx = 0;
					oldEdge = null;
					edgeAct = new EdgeList();
					for(x = 0; x < w.par.itsGP.itsSize.sXend; x++)
					{
						xW = w.par.itsGP.itsSize.StoWx(x);
						// add to Active, all edges that this X point has reached
						itEl = edgeSL.values().iterator();
						while(itEl.hasNext())
						{
							e = itEl.next();
							if((e.x1 <= xW) && (!edgeAct.containsKey(e.id)))
								edgeAct.put(e.id, e);
						}
						// remove all edges this X point has passed
						itEl = edgeAct.values().iterator();
						while(itEl.hasNext())
						{
							e = itEl.next();
							if(e.x2 < xW)
							{
								// remove from edgeAct using this iterator,
								// to avoid concurrent modification exception
								itEl.remove();
								// also remove from edgeSL
								edgeSL.remove(e.id);
							}
						}
						// Now edgeAct has all active edges
						newEdge = w.par.findClosest(edgeAct, xW);
						if(!w.par.matchID(newEdge, oldEdge))
						{
							if(oldEdge != null)
							{
								shade = w.par.zToColor((oldEdge.z1 + oldEdge.z2) / 2.0);
								w.par.itsGP.drawLine(oldx, y, x-1, y, new Color(shade, shade, shade));
							}
							if(newEdge != null)
								oldx = x+1;
							oldEdge = newEdge;
						}
					}
				}
			}
		}
	}
}
