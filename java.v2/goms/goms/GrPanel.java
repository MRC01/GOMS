package goms;

import java.awt.*;
import java.awt.event.*;
import java.awt.image.*;
import javax.swing.*;

/** This is a panel used to draw graphics.
 */
public class GrPanel extends JPanel
{

	boolean			bufModeDual;
	int				idxImgScr, idxImgBuf;
	BufferedImage	bufImg[];
	Graphics		gphImg[];
	ScreenWorld		itsSize;

	public GrPanel() throws Exception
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

	/*	When resized, redefine the Screen-World coordinates
		And create new image buffers and graphics.
	*/
	public void resized()
	{
		init(getWidth(), getHeight());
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

	// Draw line giving world coordinates
	public void drawLineWC(Vector p1, Vector p2, Color c)
	{
		drawLineWC(p1.v[0], p1.v[1], p2.v[0], p2.v[1], c);
	}
	public void drawLineWC(double x1, double y1, double x2, double y2, Color c)
	{
		int		x1s, y1s, x2s, y2s;

		x1s = itsSize.WtoSx(x1);
		y1s = itsSize.WtoSy(y1);
		x2s = itsSize.WtoSx(x2);
		y2s = itsSize.WtoSy(y2);
		drawLine(x1s, y1s, x2s, y2s, c);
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
