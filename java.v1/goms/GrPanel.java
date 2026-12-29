/*	File: GrPanel.java
	Handles on-screen graphics for GOMS
*/

package goms;

import java.awt.*;
import java.awt.image.*;
import javax.swing.*;

/*	This is the JPanel that handles the graphics.

	By default, it is double-buffered.
		Drawing happens in the non-displayed image buffer.
		When you want to see it, call swapBuf(), then showPanel()
	It can operate single-buffered.
		Here, drawing happens in the displayed image guffer.
		When you want to see it, call showPanel()

	Note: users of this class always specify colors as Color objects.
	Internally, some operations are done directly to the BufferedImage,
		while others are done to the Graphics that wraps the BufferedImage.
	BufferedImage uses packed int RGB for colors, Graphics uses Color objects.
	This code converts as needed for its internal operations.
*/
public class GrPanel extends JPanel
{
	public static final int
			DEFAULT_WIDTH = 1200,
			DEFAULT_HEIGHT = 1000;
	/*
	public static final int
				COLOR_RGB_BLACK = 0,
				COLOR_RGB_WHITE = (255 << 16) | (255 << 8) | 255,
				COLOR_RGB_GREY_LIGHT = (128 << 16) | (128 << 8) | 128,
				COLOR_RGB_GREY_DARK = (64 << 16) | (64 << 8) | 64;
	*/
	public static final int
			COLOR_RGB_BLACK = Color.BLACK.getRGB(),
			COLOR_RGB_WHITE = Color.WHITE.getRGB(),
			COLOR_RGB_LIGHT_GRAY = Color.LIGHT_GRAY.getRGB(),
			COLOR_RGB_DARK_GRAY = Color.DARK_GRAY.getRGB();

	boolean			bufModeDual;
	int				xSize, ySize,
					idxImgScr, idxImgBuf;
	BufferedImage	bufImg[];
	Graphics		gphImg[];

	public void init()
	{
		init(DEFAULT_WIDTH, DEFAULT_HEIGHT, true);
	}
	public void init(boolean modeDual)
	{
		init(DEFAULT_WIDTH, DEFAULT_HEIGHT, modeDual);
	}
	public void init(int xs, int ys)
	{
		init(xs, ys, true);
	}
	public void init(int xs, int ys, boolean modeDual)
	{
		bufModeDual = modeDual;
		xSize = xs;
		ySize = ys;
		bufImg = new BufferedImage[2];
		bufImg[0] = new BufferedImage(xSize, ySize, BufferedImage.TYPE_INT_RGB);
		bufImg[1] = new BufferedImage(xSize, ySize, BufferedImage.TYPE_INT_RGB);
		gphImg = new Graphics[2];
		gphImg[0] = bufImg[0].getGraphics();
		gphImg[1] = bufImg[1].getGraphics();
		idxImgScr = 0;
		idxImgBuf = bufModeDual ? 1 : 0;

		setBackground(Color.BLACK);
	}

	public Dimension getPreferredSize()
	{
		return new Dimension(xSize, ySize);
	}

	// Java Swing calls this to draw the screen.
	protected void paintComponent(Graphics g) {
		super.paintComponent(g);

		// draw the computed, buffered data
		g.drawImage(bufImg[idxImgScr], 0, 0, null);
	}

	public void clearScreen()
	{
		gphImg[idxImgBuf].clearRect(0, 0, xSize, ySize);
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
		//MRC:debug
		//System.out.printf("line color: %s\n", c.toString());
		gphImg[idxImgBuf].setColor(c);
		gphImg[idxImgBuf].drawLine(x1, y1, x2, y2);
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
}
