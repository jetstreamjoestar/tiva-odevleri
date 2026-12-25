/*
 * Created by SharpDevelop.
 * User: jetstreamjoestar
 * Date: 2.12.2026
 * Time: 19:19
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace odevv
{
	/// <summary>
	/// Description of MainForm.
	/// </summary>
	public partial class MainForm : Form
	{
		public MainForm()
		{
			//
			// The InitializeComponent() call is required for Windows Forms designer support.
			//
			InitializeComponent();
			
			//
			// TODO: Add constructor code after the InitializeComponent() call.
			//
		}
		
		void TextBox1TextChanged(object sender, EventArgs e)
		{
			
		}
		
		void Label1Click(object sender, EventArgs e)
		{
			
		}
		
		void Button1Click(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen == false){                // port kapalıysa
    serialPort1.PortName = textBoxComNo.Text;   // kutudaki COM numarası
    serialPort1.BaudRate = 9600;                // Tiva ile aynı hız
    serialPort1.Open();                         // portu aç
}
		}
		
		void Button3Click(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen == true){
    		serialPort1.Close();
			}			
		}
		
		void Button2Click(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen == true){
    serialPort1.Write("*" + textBoxVeri.Text + "\n");   // başına *, sonuna \n  
}
		}
		
		void Button4Click(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen == true){
    textBoxSaat.Text = DateTime.Now.ToString("HH:mm:ss");   // windows saatini al
    serialPort1.Write("#" + textBoxSaat.Text);              // başına # koyup yolla
}
		}
	}
}
