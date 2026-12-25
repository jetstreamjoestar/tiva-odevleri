/*
 * Created by SharpDevelop.
 * User: jetstreamjoestar
 * Date: 2.12.2026
 * Time: 19:19
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace odevv
{
	partial class MainForm
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;
		
		/// <summary>
		/// Disposes resources used by the form.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}
		
		/// <summary>
		/// This method is required for Windows Forms designer support.
		/// Do not change the method contents inside the source code editor. The Forms designer might
		/// not be able to load this method if it was changed manually.
		/// </summary>
		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.label1 = new System.Windows.Forms.Label();
			this.textBoxComNo = new System.Windows.Forms.TextBox();
			this.button1 = new System.Windows.Forms.Button();
			this.button2 = new System.Windows.Forms.Button();
			this.textBoxVeri = new System.Windows.Forms.TextBox();
			this.label2 = new System.Windows.Forms.Label();
			this.button3 = new System.Windows.Forms.Button();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.textBoxSaat = new System.Windows.Forms.Button();
			this.label3 = new System.Windows.Forms.Label();
			this.labelSicaklik = new System.Windows.Forms.Label();
			this.SuspendLayout();
			// 
			// label1
			// 
			this.label1.Location = new System.Drawing.Point(114, 58);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(143, 27);
			this.label1.TabIndex = 0;
			this.label1.Text = "port numarası";
			this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			this.label1.Click += new System.EventHandler(this.Label1Click);
			// 
			// textBoxComNo
			// 
			this.textBoxComNo.Location = new System.Drawing.Point(99, 88);
			this.textBoxComNo.Name = "textBoxComNo";
			this.textBoxComNo.Size = new System.Drawing.Size(173, 20);
			this.textBoxComNo.TabIndex = 1;
			this.textBoxComNo.TextChanged += new System.EventHandler(this.TextBox1TextChanged);
			// 
			// button1
			// 
			this.button1.Location = new System.Drawing.Point(296, 79);
			this.button1.Name = "button1";
			this.button1.Size = new System.Drawing.Size(114, 37);
			this.button1.TabIndex = 2;
			this.button1.Text = "Port Ac";
			this.button1.UseVisualStyleBackColor = true;
			this.button1.Click += new System.EventHandler(this.Button1Click);
			// 
			// button2
			// 
			this.button2.Location = new System.Drawing.Point(296, 215);
			this.button2.Name = "button2";
			this.button2.Size = new System.Drawing.Size(114, 37);
			this.button2.TabIndex = 5;
			this.button2.Text = "Gonder";
			this.button2.UseVisualStyleBackColor = true;
			this.button2.Click += new System.EventHandler(this.Button2Click);
			// 
			// textBoxVeri
			// 
			this.textBoxVeri.Location = new System.Drawing.Point(99, 224);
			this.textBoxVeri.Name = "textBoxVeri";
			this.textBoxVeri.Size = new System.Drawing.Size(173, 20);
			this.textBoxVeri.TabIndex = 4;
			// 
			// label2
			// 
			this.label2.Location = new System.Drawing.Point(114, 194);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(143, 27);
			this.label2.TabIndex = 3;
			this.label2.Text = "gidecek";
			this.label2.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// button3
			// 
			this.button3.Location = new System.Drawing.Point(432, 79);
			this.button3.Name = "button3";
			this.button3.Size = new System.Drawing.Size(114, 37);
			this.button3.TabIndex = 6;
			this.button3.Text = "Port Kapa";
			this.button3.UseVisualStyleBackColor = true;
			this.button3.Click += new System.EventHandler(this.Button3Click);
			// 
			// textBoxSaat
			// 
			this.textBoxSaat.Location = new System.Drawing.Point(432, 215);
			this.textBoxSaat.Name = "textBoxSaat";
			this.textBoxSaat.Size = new System.Drawing.Size(114, 37);
			this.textBoxSaat.TabIndex = 8;
			this.textBoxSaat.Text = "saat guncelle";
			this.textBoxSaat.UseVisualStyleBackColor = true;
			this.textBoxSaat.Click += new System.EventHandler(this.Button4Click);
			// 
			// serialPort1
			// 
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			// 
			// label3
			// 
			this.label3.Location = new System.Drawing.Point(114, 300);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(143, 27);
			this.label3.TabIndex = 9;
			this.label3.Text = "sicaklik";
			this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// labelSicaklik
			// 
			this.labelSicaklik.Font = new System.Drawing.Font("Microsoft Sans Serif", 20F, System.Drawing.FontStyle.Bold);
			this.labelSicaklik.Location = new System.Drawing.Point(99, 330);
			this.labelSicaklik.Name = "labelSicaklik";
			this.labelSicaklik.Size = new System.Drawing.Size(173, 45);
			this.labelSicaklik.TabIndex = 10;
			this.labelSicaklik.Text = "--.- °C";
			this.labelSicaklik.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// MainForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(1337, 542);
			this.Controls.Add(this.labelSicaklik);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.button3);
			this.Controls.Add(this.button2);
			this.Controls.Add(this.textBoxVeri);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.button1);
			this.Controls.Add(this.textBoxComNo);
			this.Controls.Add(this.label1);
			this.Name = "MainForm";
			this.Text = "odevv";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.Label labelSicaklik;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Button textBoxSaat;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Button button3;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.TextBox textBoxVeri;
		private System.Windows.Forms.Button button2;
		private System.Windows.Forms.Button button1;
		private System.Windows.Forms.TextBox textBoxComNo;
		private System.Windows.Forms.Label label1;
	}
}
