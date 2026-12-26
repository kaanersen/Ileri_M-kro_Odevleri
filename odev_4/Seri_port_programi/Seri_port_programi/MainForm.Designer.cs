namespace Seri_port_programi
{
	partial class MainForm
	{
		private System.ComponentModel.IContainer components = null;

		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}

		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.lblPort = new System.Windows.Forms.Label();
			this.cmbPort = new System.Windows.Forms.ComboBox();
			this.btnBaglan = new System.Windows.Forms.Button();
			this.lblSaat = new System.Windows.Forms.Label();
			this.txtSaat = new System.Windows.Forms.TextBox();
			this.btnGonder = new System.Windows.Forms.Button();
			this.btnPcSaati = new System.Windows.Forms.Button();
			this.lblMetin = new System.Windows.Forms.Label();
			this.txtMetin = new System.Windows.Forms.TextBox();
			this.btnMetinGonder = new System.Windows.Forms.Button();
			this.SuspendLayout();
			// 
			// lblPort
			// 
			this.lblPort.Location = new System.Drawing.Point(20, 24);
			this.lblPort.Name = "lblPort";
			this.lblPort.Size = new System.Drawing.Size(80, 20);
			this.lblPort.TabIndex = 0;
			this.lblPort.Text = "COM Port:";
			// 
			// cmbPort
			// 
			this.cmbPort.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.cmbPort.FormattingEnabled = true;
			this.cmbPort.Location = new System.Drawing.Point(110, 20);
			this.cmbPort.Name = "cmbPort";
			this.cmbPort.Size = new System.Drawing.Size(130, 24);
			this.cmbPort.TabIndex = 1;
			// 
			// btnBaglan
			// 
			this.btnBaglan.Location = new System.Drawing.Point(255, 18);
			this.btnBaglan.Name = "btnBaglan";
			this.btnBaglan.Size = new System.Drawing.Size(130, 28);
			this.btnBaglan.TabIndex = 2;
			this.btnBaglan.Text = "Bağlan";
			this.btnBaglan.UseVisualStyleBackColor = true;
			this.btnBaglan.Click += new System.EventHandler(this.BtnBaglanClick);
			// 
			// lblSaat
			// 
			this.lblSaat.Location = new System.Drawing.Point(20, 74);
			this.lblSaat.Name = "lblSaat";
			this.lblSaat.Size = new System.Drawing.Size(80, 20);
			this.lblSaat.TabIndex = 3;
			this.lblSaat.Text = "Saat:";
			// 
			// txtSaat
			// 
			this.txtSaat.Location = new System.Drawing.Point(110, 70);
			this.txtSaat.Name = "txtSaat";
			this.txtSaat.Size = new System.Drawing.Size(130, 22);
			this.txtSaat.TabIndex = 4;
			this.txtSaat.Text = "12:00:00";
			// 
			// btnGonder
			// 
			this.btnGonder.Location = new System.Drawing.Point(255, 68);
			this.btnGonder.Name = "btnGonder";
			this.btnGonder.Size = new System.Drawing.Size(130, 28);
			this.btnGonder.TabIndex = 5;
			this.btnGonder.Text = "Saati Gönder";
			this.btnGonder.UseVisualStyleBackColor = true;
			this.btnGonder.Click += new System.EventHandler(this.BtnGonderClick);
			// 
			// btnPcSaati
			// 
			this.btnPcSaati.Location = new System.Drawing.Point(255, 102);
			this.btnPcSaati.Name = "btnPcSaati";
			this.btnPcSaati.Size = new System.Drawing.Size(130, 28);
			this.btnPcSaati.TabIndex = 6;
			this.btnPcSaati.Text = "PC Saatini Gönder";
			this.btnPcSaati.UseVisualStyleBackColor = true;
			this.btnPcSaati.Click += new System.EventHandler(this.BtnPcSaatiClick);
			// 
			// lblMetin
			// 
			this.lblMetin.Location = new System.Drawing.Point(20, 154);
			this.lblMetin.Name = "lblMetin";
			this.lblMetin.Size = new System.Drawing.Size(80, 20);
			this.lblMetin.TabIndex = 7;
			this.lblMetin.Text = "LCD Yazısı:";
			// 
			// txtMetin
			// 
			this.txtMetin.Location = new System.Drawing.Point(110, 150);
			this.txtMetin.Name = "txtMetin";
			this.txtMetin.Size = new System.Drawing.Size(130, 22);
			this.txtMetin.TabIndex = 8;
			this.txtMetin.Text = "MERHABA";
			// 
			// btnMetinGonder
			// 
			this.btnMetinGonder.Location = new System.Drawing.Point(255, 148);
			this.btnMetinGonder.Name = "btnMetinGonder";
			this.btnMetinGonder.Size = new System.Drawing.Size(130, 28);
			this.btnMetinGonder.TabIndex = 9;
			this.btnMetinGonder.Text = "Yazıyı Gönder";
			this.btnMetinGonder.UseVisualStyleBackColor = true;
			this.btnMetinGonder.Click += new System.EventHandler(this.BtnMetinGonderClick);
			// 
			// MainForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(405, 200);
			this.Controls.Add(this.lblPort);
			this.Controls.Add(this.cmbPort);
			this.Controls.Add(this.btnBaglan);
			this.Controls.Add(this.lblSaat);
			this.Controls.Add(this.txtSaat);
			this.Controls.Add(this.btnGonder);
			this.Controls.Add(this.btnPcSaati);
			this.Controls.Add(this.lblMetin);
			this.Controls.Add(this.txtMetin);
			this.Controls.Add(this.btnMetinGonder);
			this.Name = "MainForm";
			this.Text = "Seri Port Programı";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Label lblPort;
		private System.Windows.Forms.ComboBox cmbPort;
		private System.Windows.Forms.Button btnBaglan;
		private System.Windows.Forms.Label lblSaat;
		private System.Windows.Forms.TextBox txtSaat;
		private System.Windows.Forms.Button btnGonder;
		private System.Windows.Forms.Button btnPcSaati;
		private System.Windows.Forms.Label lblMetin;
		private System.Windows.Forms.TextBox txtMetin;
		private System.Windows.Forms.Button btnMetinGonder;
	}
}
