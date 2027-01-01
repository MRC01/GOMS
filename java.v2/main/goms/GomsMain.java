package goms;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;
import javax.swing.plaf.*;
import java.util.*;

import goms.gui.*;

/*	GomsMain: the execution entry point for the GOMS application.
  * This public class is just a wrapper that reads cmd line args and launches MainGui.
  * The main class is MainGui.
  *
*/
public class GomsMain
{
	public static MainGui	ourMainGui;

	public static void main(String args[])
	{
		JFrame	f;
		int		i, fontSize = 0;
		String	fName = null;

		// parse the args
		for(i = 0; i < args.length; i++)
		{
			if(args[i].equals("-file"))
			{
				fName = args[++i];
			}
			else if(args[i].equals("-font"))
			{
				try
				{
					fontSize = Integer.parseInt(args[++i]);
				}
				catch(Exception e)
				{
					System.out.println(e.getMessage());
				}
			}
		}

		// Adjust the default font size (Swing tends to use a small font)
		if(fontSize != 0)
			setUIFont(fontSize);

		/*	Try to disable dynamic layout,
				so resizing events aren't sent until the resizing is complete.
			This is more efficient, as it prevents redrawing while the user is resizing the screen.
			But it's not always supported, sometimes does nothing.
			Yet it doesn't hurt to try...
		*/
		Toolkit.getDefaultToolkit().setDynamicLayout(false);
		// Fire up the GUI
		f = new JFrame("GOMS Main");
		f.setDefaultCloseOperation(JFrame.DO_NOTHING_ON_CLOSE);
		f.addWindowListener(
				new WindowAdapter()
				{
					public void windowClosing(WindowEvent we)
					{
						shutdown();
					}
				}
			);
		f.addComponentListener(
				new ComponentAdapter()
				{
					public void componentResized(ComponentEvent ce)
					{
						resized();
					}
				}
			);
		ourMainGui = MainGui.create(f);
		ourMainGui.init(fName);
		f.setContentPane(ourMainGui);
		f.pack();
		f.setVisible(true);
	}

	public static void shutdown()
	{
		ourMainGui.shutdown();
	}

	public static void resized()
	{
		ourMainGui.resized();
	}

	// adjusts the default font size for all Swing components. Does not change the style or name.
	// size is relative: setUIFont(3); OR setUIFont(-1);
	public static void setUIFont(int sizeInc)
	{
		FontUIResource	font;
		// Intentional use of non-typed Enumeration; it can hold different kinds of things
		Enumeration	keys = UIManager.getDefaults().keys();
		while(keys.hasMoreElements())
		{
			Object key = keys.nextElement();
			Object value = UIManager.get(key);
			if(value instanceof FontUIResource)
			{
				font = (FontUIResource)value;
				font = new FontUIResource(font.getName(), font.getStyle(), font.getSize() + sizeInc);
				UIManager.put(key, font);
			}
		}
	}
}
