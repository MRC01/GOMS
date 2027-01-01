package goms.gui;

import java.io.*;
import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import goms.*;

// This is the main GUI class, the primary container that fills the JFrame.
// It instantiates & arranges the other GUI elements.
public class MainGui extends Container implements ActionListener
{
	protected static MainGui	ourSelf;

	// GUI stuff
	GrPanel			itsRoot;
	JFrame			itsFrame;
	// Main menu
	JMenuBar		itsMenuBar;
	JMenu			itsMenuFile, itsMenuHelp;
	JMenuItem		itsMFNew, itsMFOpen, itsMFSave, itsMFExit,
					itsMHAbout;

	PicView			itsPicView;

	public static MainGui create(JFrame f)
	{
		ourSelf = new MainGui(f);
		return ourSelf;
	}

	protected MainGui(JFrame f)
	{
		super();
		itsFrame = f;
	}

	public static MainGui get()
	{
		return ourSelf;
	}

	public void init(String fName)
	{
		GridBagLayout		gb;
		GridBagConstraints	gbc;

		gb = new GridBagLayout();
		gbc = new GridBagConstraints();
		try
		{
			setLayout(gb);
			// Create the menu
			itsMenuBar = new JMenuBar();
			itsFrame.setJMenuBar(itsMenuBar);
			// File
			itsMenuFile = new JMenu("File");
			itsMenuFile.setMnemonic('F');
			itsMenuBar.add(itsMenuFile);
			itsMFNew = newMenuItem(itsMenuFile, "New", 'N');
			itsMFOpen = newMenuItem(itsMenuFile, "Open", 'O');
			itsMFSave = newMenuItem(itsMenuFile, "Save", 'S');
			itsMFExit = newMenuItem(itsMenuFile, "Exit", 'X');
			// Help
			itsMenuHelp = new JMenu("Help");
			itsMenuHelp.setMnemonic('H');
			itsMenuBar.add(itsMenuHelp);
			itsMHAbout = newMenuItem(itsMenuHelp, "About", 'A');

			// Create panels.
			itsRoot = new GrPanel();

			// Lay out the panel
			gbc.fill = GridBagConstraints.BOTH;
			gbc.gridwidth = GridBagConstraints.REMAINDER;
			gbc.weighty = 1;
			gbc.weightx = 1;
			add(itsRoot, gbc);

			// (re)set / initialize the gui to the data
			itsRoot.resetAll();
		}
		catch(Exception e)
		{
			errBox("MainGUI failed to initialize", e);
		}
	}

	protected void setPicViewPolyList(PolyList p)
	{
		if(itsPicView == null)
			itsPicView = PicView.create(itsRoot, p);
		else
			itsPicView.init(itsRoot, p);
		itsPicView.draw();
	}

	/*	About to shut down - last chance to ask user about saving.
		The default window close behavior has been set to do nothing,
		so the app exits ONLY if this function calls dispose().
	*/
	public void shutdown()
	{
		itsFrame.dispose();
	}

	public void resized()
	{
		// First resize the root panel
		itsRoot.resized();
		// Next tell the picture-view it's been resized
		if(itsPicView != null)
			itsPicView.resized();
	}

	public void actionPerformed(ActionEvent ev)
	{
		String			bc;

		bc = ev.getActionCommand();

		// menu/file/new
		if(bc.equals(itsMFNew.getText()))
		{
			newPic();
		}
		// menu/file/open
		else if(bc.equals(itsMFOpen.getText()))
		{
			fileOpen();
		}
		// menu/file/save
		else if(bc.equals(itsMFSave.getText()))
		{
			// if we already have a CharStreamer, then we're saving an existing char
			fileSave();
		}
		// menu/file/exit
		else if(bc.equals(itsMFExit.getText()))
		{
			shutdown();
		}
		// menu/help/about
		else if(bc.equals(itsMHAbout.getText()))
		{
			msgBox("About",
				"GOMS: Graphics Object Modeling System\n" +
				"An app to create, transform and view 3-D pictures.\n" +
				"Uses javax.swing, java.awt.print, and java.util.\n" +
				"Copyright 2026\n" +
				"Github: https://github.com/MRC01/GOMS\n" +
				"See README.md for instructions & details.\n" +
				"by Michael R. Clements\n" +
				"mrc@mclements.net\n" +
				"This software is distributed freely under the MIT License.\n",
				JOptionPane.PLAIN_MESSAGE);
		}
	}

	public JMenuItem newMenuItem(JMenu parent, String nam)
	{
		return newMenuItem(parent, nam, 0);
	}

	public JMenuItem newMenuItem(JMenu parent, String nam, int key)
	{
		JMenuItem	rc;

		if(key > 0)
			rc = new JMenuItem(nam, key);
		else
			rc = new JMenuItem(nam);
		rc.addActionListener(this);
		parent.add(rc);
		return rc;
	}

	public void newPic()
	{
		newPic(true);
	}

	public void newPic(boolean notifyGui)
	{
		try
		{
			// TODO: Create a new picture
			if(notifyGui)
				itsRoot.resetAll();
		}
		catch(Exception e)
		{
			errBox("Could not create new picture", e);
		}
	}

	protected void fileSave()
	{
		try
		{
			// TODO: Save the picture
		}
		catch(Exception e)
		{
			errBox("File Save Failed", e);
		}
	}

	protected PolyList fileOpen()
	{
		PolyList	rc;

		rc = fileOpen(null);
		if(rc != null)
			setPicViewPolyList(rc);
		return rc;
	}

	// Uses JFileChooser to select a file, then loads that file
	protected PolyList fileOpen(String fileName)
	{
		return getPicStreamer(true, false);
	}

	protected PolyList getPicStreamer(boolean forRead, boolean newFile)
	{
		return getPicStreamer(null, forRead, newFile);
	}

	// creates and sets the picture streamer
	// sets the member variable AND returns it
	protected PolyList getPicStreamer(File fil, boolean forRead, boolean newFile)
	{
		PolyList	rc = null;

		if(fil == null)
		{
			// Enable the user to select the file
			JFileChooser	fcDialog;
			int				fcRet;

			fcDialog = new JFileChooser();
			// Display the file dialog (modal)
			if(forRead)
				fcRet = fcDialog.showOpenDialog(this);
			else
				fcRet = fcDialog.showSaveDialog(this);
			if(fcRet != JFileChooser.APPROVE_OPTION)
				return null;
			fil = fcDialog.getSelectedFile();
		}
		if(fil != null)
		{
			// Warn if writing an unnamed char to an existing file
			if(fil.exists() && !forRead && newFile)
				if(!yesNoBox("Warning", "File already exists - overwrite?"))
					return null;
			if(forRead)
			{
				try
				{
					// load the picture
					rc = PolyList.readFile(fil.getAbsolutePath());
				}
				catch(Exception e)
				{
					errBox("Error: could not load file", e);
				}
			}
		}
		return rc;
	}

	// ---------------------------- General public methods

	public void msgBox(String mTitle, String mBody)
	{
		msgBox(mTitle, mBody, JOptionPane.PLAIN_MESSAGE);
	}

	public void msgBox(String mTitle, String mBody, int mType)
	{
		JOptionPane.showMessageDialog(this, mBody, mTitle, mType);
	}

	public void errBox(String mTitle, Throwable e)
	{
		errBox(mTitle, new Exception(e));
	}

	public void errBox(String mTitle, Exception e)
	{
		StringBuffer	whereStack	= new StringBuffer();

		for(int i = 0; i < e.getStackTrace().length; i++)
			whereStack.append('\n' ).append(e.getStackTrace()[i].toString());

		JOptionPane.showMessageDialog(this,
				"\nMessage: " + e.getMessage()
				+ "\nType: " + e.getClass().getName()
				+ "\nWhere:" + whereStack.toString(),
				mTitle, JOptionPane.ERROR_MESSAGE);
	}

	public boolean yesNoBox(String mTitle, String mBody)
	{
		int	rc;
		rc = JOptionPane.showConfirmDialog(this, mBody, mTitle, JOptionPane.YES_NO_OPTION);
		return (rc == JOptionPane.YES_OPTION);
	}

	public String inputBox(String mTitle)
	{
		return JOptionPane.showInputDialog(mTitle);
	}
}
