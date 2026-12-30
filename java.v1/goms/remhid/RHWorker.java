/*	File: RHWorker.java
	The main loop for hidden line removal.
	Launched by class remhid.
*/

package goms.remhid;

import java.util.Iterator;
import java.awt.Color;

import goms.*;

public class RHWorker
{
	public GrPanel	pan;
	public remhid	rh;
	public int		yStart, yEnd;
	RHThread		myThread;

	public void start() throws Exception
	{
		myThread = new RHThread();
		myThread.w = this;
		myThread.start();
	}

	public void join() throws Exception
	{
		myThread.join();
	}

	protected class RHThread extends Thread
	{
		RHWorker	w;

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
				yW = w.rh.sw.StoWy(y);
				edgeSL = w.rh.buildEL(yW, w.rh.pollSrc);
				if(!edgeSL.isEmpty())
				{
					oldx = 0;
					oldEdge = null;
					edgeAct = new EdgeList();
					for(x = 0; x < w.rh.sw.sXend; x++)
					{
						xW = w.rh.sw.StoWx(x);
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
						newEdge = w.rh.findClosest(edgeAct, xW);
						if(!w.rh.matchID(newEdge, oldEdge))
						{
							if(oldEdge != null)
							{
								shade = w.rh.zToColor((oldEdge.z1 + oldEdge.z2) / 2.0);
								w.pan.drawLine(oldx, y, x-1, y, new Color(shade, shade, shade));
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
