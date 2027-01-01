package goms.gui;

import java.awt.*;
import java.awt.event.*;
import java.awt.image.*;
import javax.swing.*;

import goms.*;

/** This is the GUI's root panel, used to draw graphics.
 */
public class PanelRoot extends JPanel
{

	ScreenWorld		itsSize;
	boolean			bufModeDual;
	int				idxImgScr, idxImgBuf;
	BufferedImage	bufImg[];
	Graphics		gphImg[];

	public PanelRoot() throws Exception
	{
		super();
		itsSize = new ScreenWorld();
		bufModeDual = true;
	}

	public void init(int xs, int ys)
	{
		init(xs, ys, true);
	}
	public void init(int xs, int ys, boolean bufMode)
	{
		itsSize.init(xs, ys);
		bufModeDual = bufMode;
		bufImg = new BufferedImage[2];
		bufImg[0] = new BufferedImage(itsSize.sXsize, itsSize.sYsize, BufferedImage.TYPE_INT_RGB);
		bufImg[1] = new BufferedImage(itsSize.sXsize, itsSize.sYsize, BufferedImage.TYPE_INT_RGB);
		gphImg = new Graphics[2];
		gphImg[0] = bufImg[0].getGraphics();
		gphImg[1] = bufImg[1].getGraphics();
		idxImgScr = 0;
		idxImgBuf = bufModeDual ? 1 : 0;
		setBackground(Color.BLACK);
	}

	public Dimension getPreferredSize()
	{
		return new Dimension(itsSize.sXsize, itsSize.sYsize);
	}

	public void resized()
	{
		// Get this panel's size, not the JFrame's size
		init(getWidth(), getHeight(), bufModeDual);
		//MRC:debug
		//System.err.printf("size: root %d,%d\n",getWidth(), getHeight());
	}

	// Java Swing calls this to draw the screen.
	protected void paintComponent(Graphics g) {
		super.paintComponent(g);

		// draw the computed, buffered data
		g.drawImage(bufImg[idxImgScr], 0, 0, null);
	}

	public void clearScreen()
	{
		gphImg[idxImgBuf].clearRect(0, 0, itsSize.sXsize, itsSize.sYsize);
	}

	/* Call this to set a point.
		NOTE: this only sets the off-screen (non-displayed) buffer;
		it's thread-safe and does not access graphics.
	*/
	public void drawPoint(int x, int y)
	{
		drawPoint(x, y, Color.LIGHT_GRAY);
	}
	public void drawPoint(int x, int y, Color c)
	{
		bufImg[idxImgBuf].setRGB(x, y, c.getRGB());
	}

	/* Call this to draw a line.
		NOTE: this draws on the off-screen (non-displayed) buffer;
		it's thread-safe and does not access graphics.
	*/
	public void drawLine(int x1, int y1, int x2, int y2)
	{
		drawLine(x1, y1, x2, y2, Color.LIGHT_GRAY);
	}
	public void drawLine(Vector p1, Vector p2, Color c)
	{
		drawLine((int)(p1.v[0]+0.5), (int)(p1.v[1]+0.5), (int)(p2.v[0]+0.5), (int)(p2.v[1]+0.5), c);
	}
	public void drawLine(int x1, int y1, int x2, int y2, Color c)
	{
		// Synchronize because multiple threads may draw into this buffer
		synchronized(this)
		{
			gphImg[idxImgBuf].setColor(c);
			gphImg[idxImgBuf].drawLine(x1, y1, x2, y2);
		}
	}

	/* Call this to swap the image buffers.
		Do this after processing a new screen image.
	*/
	public void swapBuf()
	{
		idxImgScr = (idxImgScr == 0 ? 1 : 0);
		idxImgBuf = (idxImgBuf == 0 ? 1 : 0);
	}

	// Call this to tell Java to show the screen
	public void showPanel()
	{
		repaint();
	}

	// Tell all panels to reset their data (a hard "revertAll")
	public void resetAll() throws Exception
	{
	}

	// Apply the GUI to the data - implemented by subclasses
	public void applyAll()
	{
	}

	// Revert the GUI to the data - implemented by subclasses
	public void revertAll()
	{
	}
}
