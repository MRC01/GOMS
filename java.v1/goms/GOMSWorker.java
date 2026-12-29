/*
 * File: GOMSWorker.java
 *
 * Processing thread for 3-D graphics
*/

package goms;

/* GOMSWorker is a "reusable" thread.
	You set it up once, and you can call start() and join() repeatedly.
	Every time you call start(), it fires a new GOMSThread to do the work.

	To use it, subclass GOMSWorker.GOMSThread and override its run() method.
	GOMSWorker.GOMSThread defines run() as abstract in order to
		remind & force subclasses to override it.

	To run the thread, call GOMSWorker.start().
	To join the thread, call GOMSWorker.join().
*/
public class GOMSWorker<T extends GOMSWorker.GOMSThread>
{
	Class<T>	myThreadClass;
	protected T	myThread;

	public GOMSWorker(Class<T> threadClass)
	{
		myThreadClass = threadClass;
	}

	public void start() throws Exception
	{
		myThread = myThreadClass.getConstructor().newInstance();
		myThread.w = this;
		myThread.start();
	}

	public void join() throws Exception
	{
		myThread.join();
	}

	/* GOMSThread is the one-time-use Thread used by GOMSWorker,
		which creates a new one every start().
	*/
	public abstract class GOMSThread extends Thread
	{
		public GOMSWorker	w;

		public GOMSThread() { super(); }

		public abstract void run();
	}
}
