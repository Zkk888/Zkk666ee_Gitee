namespace PersonalFinanceSystem
{
    partial class homepage
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(homepage));
            this.menuStrip1 = new System.Windows.Forms.MenuStrip();
            this.系统管理SToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.退出XCtrlXToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.收支管理ToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.添加收支PCtrlPToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.添加收支项目ToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.统计查询CCtrlCToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.基本资料ToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.用户管理UCtrlUToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.帮助HToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.关于ACtrlAToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.修改密码ToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.contextMenuStrip1 = new System.Windows.Forms.ContextMenuStrip(this.components);
            this.fontDialog1 = new System.Windows.Forms.FontDialog();
            this.toolStrip1 = new System.Windows.Forms.ToolStrip();
            this.toolStripButton1 = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton3 = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton2 = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton4 = new System.Windows.Forms.ToolStripButton();
            this.statusStrip1 = new System.Windows.Forms.StatusStrip();
            this.toolStripStatusLabel1 = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel2 = new System.Windows.Forms.ToolStripStatusLabel();
            this.添加收支类别XToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.收支明细管理IToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.menuStrip1.SuspendLayout();
            this.toolStrip1.SuspendLayout();
            this.statusStrip1.SuspendLayout();
            this.SuspendLayout();
            // 
            // menuStrip1
            // 
            this.menuStrip1.AutoSize = false;
            this.menuStrip1.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.menuStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.menuStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.系统管理SToolStripMenuItem,
            this.收支管理ToolStripMenuItem,
            this.基本资料ToolStripMenuItem,
            this.帮助HToolStripMenuItem});
            this.menuStrip1.Location = new System.Drawing.Point(0, 0);
            this.menuStrip1.Name = "menuStrip1";
            this.menuStrip1.Padding = new System.Windows.Forms.Padding(11, 3, 0, 3);
            this.menuStrip1.RenderMode = System.Windows.Forms.ToolStripRenderMode.System;
            this.menuStrip1.Size = new System.Drawing.Size(1002, 72);
            this.menuStrip1.TabIndex = 0;
            this.menuStrip1.Text = "menuStrip1";
            this.menuStrip1.ItemClicked += new System.Windows.Forms.ToolStripItemClickedEventHandler(this.menuStrip1_ItemClicked);
            // 
            // 系统管理SToolStripMenuItem
            // 
            this.系统管理SToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.退出XCtrlXToolStripMenuItem});
            this.系统管理SToolStripMenuItem.Name = "系统管理SToolStripMenuItem";
            this.系统管理SToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.S)));
            this.系统管理SToolStripMenuItem.Size = new System.Drawing.Size(141, 66);
            this.系统管理SToolStripMenuItem.Text = "系统管理(S)";
            // 
            // 退出XCtrlXToolStripMenuItem
            // 
            this.退出XCtrlXToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.退出XCtrlXToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("退出XCtrlXToolStripMenuItem.Image")));
            this.退出XCtrlXToolStripMenuItem.Name = "退出XCtrlXToolStripMenuItem";
            this.退出XCtrlXToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.X)));
            this.退出XCtrlXToolStripMenuItem.Size = new System.Drawing.Size(238, 32);
            this.退出XCtrlXToolStripMenuItem.Text = "退出(X)";
            this.退出XCtrlXToolStripMenuItem.Click += new System.EventHandler(this.退出XCtrlXToolStripMenuItem_Click);
            // 
            // 收支管理ToolStripMenuItem
            // 
            this.收支管理ToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.添加收支PCtrlPToolStripMenuItem,
            this.添加收支类别XToolStripMenuItem,
            this.添加收支项目ToolStripMenuItem,
            this.收支明细管理IToolStripMenuItem,
            this.统计查询CCtrlCToolStripMenuItem});
            this.收支管理ToolStripMenuItem.Name = "收支管理ToolStripMenuItem";
            this.收支管理ToolStripMenuItem.Size = new System.Drawing.Size(166, 66);
            this.收支管理ToolStripMenuItem.Text = "收支管理（E）";
            this.收支管理ToolStripMenuItem.Click += new System.EventHandler(this.收支管理ToolStripMenuItem_Click);
            // 
            // 添加收支PCtrlPToolStripMenuItem
            // 
            this.添加收支PCtrlPToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.添加收支PCtrlPToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("添加收支PCtrlPToolStripMenuItem.Image")));
            this.添加收支PCtrlPToolStripMenuItem.Name = "添加收支PCtrlPToolStripMenuItem";
            this.添加收支PCtrlPToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.P)));
            this.添加收支PCtrlPToolStripMenuItem.Size = new System.Drawing.Size(333, 32);
            this.添加收支PCtrlPToolStripMenuItem.Text = "收支管理(P)... ";
            this.添加收支PCtrlPToolStripMenuItem.Click += new System.EventHandler(this.添加收支PCtrlPToolStripMenuItem_Click);
            // 
            // 添加收支项目ToolStripMenuItem
            // 
            this.添加收支项目ToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.添加收支项目ToolStripMenuItem.Image = global::PersonalFinanceSystem.Properties.Resources.屏幕截图_2022_05_04_124327;
            this.添加收支项目ToolStripMenuItem.Name = "添加收支项目ToolStripMenuItem";
            this.添加收支项目ToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.L)));
            this.添加收支项目ToolStripMenuItem.Size = new System.Drawing.Size(333, 32);
            this.添加收支项目ToolStripMenuItem.Text = "收支项目管理(L)...";
            this.添加收支项目ToolStripMenuItem.Click += new System.EventHandler(this.添加收支项目ToolStripMenuItem_Click);
            // 
            // 统计查询CCtrlCToolStripMenuItem
            // 
            this.统计查询CCtrlCToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.统计查询CCtrlCToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("统计查询CCtrlCToolStripMenuItem.Image")));
            this.统计查询CCtrlCToolStripMenuItem.Name = "统计查询CCtrlCToolStripMenuItem";
            this.统计查询CCtrlCToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.C)));
            this.统计查询CCtrlCToolStripMenuItem.Size = new System.Drawing.Size(333, 32);
            this.统计查询CCtrlCToolStripMenuItem.Text = "统计查询(C)... ";
            this.统计查询CCtrlCToolStripMenuItem.Click += new System.EventHandler(this.统计查询CCtrlCToolStripMenuItem_Click);
            // 
            // 基本资料ToolStripMenuItem
            // 
            this.基本资料ToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.用户管理UCtrlUToolStripMenuItem});
            this.基本资料ToolStripMenuItem.Name = "基本资料ToolStripMenuItem";
            this.基本资料ToolStripMenuItem.Size = new System.Drawing.Size(167, 66);
            this.基本资料ToolStripMenuItem.Text = "基本资料（D）";
            // 
            // 用户管理UCtrlUToolStripMenuItem
            // 
            this.用户管理UCtrlUToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.用户管理UCtrlUToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("用户管理UCtrlUToolStripMenuItem.Image")));
            this.用户管理UCtrlUToolStripMenuItem.Name = "用户管理UCtrlUToolStripMenuItem";
            this.用户管理UCtrlUToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.U)));
            this.用户管理UCtrlUToolStripMenuItem.Size = new System.Drawing.Size(297, 32);
            this.用户管理UCtrlUToolStripMenuItem.Text = "用户管理(U)...";
            this.用户管理UCtrlUToolStripMenuItem.Click += new System.EventHandler(this.用户管理UCtrlUToolStripMenuItem_Click);
            // 
            // 帮助HToolStripMenuItem
            // 
            this.帮助HToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.关于ACtrlAToolStripMenuItem,
            this.修改密码ToolStripMenuItem});
            this.帮助HToolStripMenuItem.Name = "帮助HToolStripMenuItem";
            this.帮助HToolStripMenuItem.Size = new System.Drawing.Size(125, 66);
            this.帮助HToolStripMenuItem.Text = "帮助（H）";
            // 
            // 关于ACtrlAToolStripMenuItem
            // 
            this.关于ACtrlAToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.关于ACtrlAToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("关于ACtrlAToolStripMenuItem.Image")));
            this.关于ACtrlAToolStripMenuItem.Name = "关于ACtrlAToolStripMenuItem";
            this.关于ACtrlAToolStripMenuItem.Size = new System.Drawing.Size(307, 32);
            this.关于ACtrlAToolStripMenuItem.Text = "关于(A)... Ctrl+A";
            this.关于ACtrlAToolStripMenuItem.Click += new System.EventHandler(this.关于ACtrlAToolStripMenuItem_Click);
            // 
            // 修改密码ToolStripMenuItem
            // 
            this.修改密码ToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.修改密码ToolStripMenuItem.Image = global::PersonalFinanceSystem.Properties.Resources._8517911;
            this.修改密码ToolStripMenuItem.Name = "修改密码ToolStripMenuItem";
            this.修改密码ToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.W)));
            this.修改密码ToolStripMenuItem.Size = new System.Drawing.Size(307, 32);
            this.修改密码ToolStripMenuItem.Text = "修改密码(W)...";
            this.修改密码ToolStripMenuItem.Click += new System.EventHandler(this.修改密码ToolStripMenuItem_Click);
            // 
            // contextMenuStrip1
            // 
            this.contextMenuStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.contextMenuStrip1.Name = "contextMenuStrip1";
            this.contextMenuStrip1.Size = new System.Drawing.Size(61, 4);
            // 
            // toolStrip1
            // 
            this.toolStrip1.AutoSize = false;
            this.toolStrip1.Font = new System.Drawing.Font("Microsoft Sans Serif", 6.6F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.toolStrip1.ImageScalingSize = new System.Drawing.Size(50, 30);
            this.toolStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripButton1,
            this.toolStripButton3,
            this.toolStripButton2,
            this.toolStripButton4});
            this.toolStrip1.Location = new System.Drawing.Point(0, 72);
            this.toolStrip1.Name = "toolStrip1";
            this.toolStrip1.RenderMode = System.Windows.Forms.ToolStripRenderMode.Professional;
            this.toolStrip1.Size = new System.Drawing.Size(1002, 69);
            this.toolStrip1.TabIndex = 2;
            this.toolStrip1.Text = "toolStrip1";
            this.toolStrip1.ItemClicked += new System.Windows.Forms.ToolStripItemClickedEventHandler(this.toolStrip1_ItemClicked);
            // 
            // toolStripButton1
            // 
            this.toolStripButton1.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton1.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton1.Image")));
            this.toolStripButton1.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton1.Name = "toolStripButton1";
            this.toolStripButton1.Size = new System.Drawing.Size(54, 66);
            this.toolStripButton1.Text = "toolStripButton1";
            this.toolStripButton1.Click += new System.EventHandler(this.toolStripButton1_Click);
            // 
            // toolStripButton3
            // 
            this.toolStripButton3.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton3.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton3.Image")));
            this.toolStripButton3.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton3.Name = "toolStripButton3";
            this.toolStripButton3.Size = new System.Drawing.Size(54, 66);
            this.toolStripButton3.Text = "toolStripButton3";
            this.toolStripButton3.Click += new System.EventHandler(this.toolStripButton3_Click);
            // 
            // toolStripButton2
            // 
            this.toolStripButton2.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton2.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton2.Image")));
            this.toolStripButton2.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton2.Name = "toolStripButton2";
            this.toolStripButton2.Size = new System.Drawing.Size(54, 66);
            this.toolStripButton2.Text = "toolStripButton2";
            this.toolStripButton2.Click += new System.EventHandler(this.toolStripButton2_Click);
            // 
            // toolStripButton4
            // 
            this.toolStripButton4.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton4.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton4.Image")));
            this.toolStripButton4.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton4.MergeAction = System.Windows.Forms.MergeAction.Insert;
            this.toolStripButton4.Name = "toolStripButton4";
            this.toolStripButton4.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.toolStripButton4.Size = new System.Drawing.Size(54, 66);
            this.toolStripButton4.Text = " ";
            this.toolStripButton4.Click += new System.EventHandler(this.toolStripButton4_Click);
            // 
            // statusStrip1
            // 
            this.statusStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.statusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel1,
            this.toolStripStatusLabel2});
            this.statusStrip1.Location = new System.Drawing.Point(0, 499);
            this.statusStrip1.Name = "statusStrip1";
            this.statusStrip1.Size = new System.Drawing.Size(1002, 26);
            this.statusStrip1.TabIndex = 3;
            this.statusStrip1.Text = "statusStrip1";
            // 
            // toolStripStatusLabel1
            // 
            this.toolStripStatusLabel1.Name = "toolStripStatusLabel1";
            this.toolStripStatusLabel1.Size = new System.Drawing.Size(39, 20);
            this.toolStripStatusLabel1.Text = "就绪";
            // 
            // toolStripStatusLabel2
            // 
            this.toolStripStatusLabel2.Name = "toolStripStatusLabel2";
            this.toolStripStatusLabel2.Size = new System.Drawing.Size(430, 20);
            this.toolStripStatusLabel2.Text = "                                                                               请选" +
    "择一个操作";
            // 
            // 添加收支类别XToolStripMenuItem
            // 
            this.添加收支类别XToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.添加收支类别XToolStripMenuItem.Image = global::PersonalFinanceSystem.Properties.Resources._8517911;
            this.添加收支类别XToolStripMenuItem.Name = "添加收支类别XToolStripMenuItem";
            this.添加收支类别XToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.X)));
            this.添加收支类别XToolStripMenuItem.Size = new System.Drawing.Size(333, 32);
            this.添加收支类别XToolStripMenuItem.Text = "收支类别管理(X)...";
            // 
            // 收支明细管理IToolStripMenuItem
            // 
            this.收支明细管理IToolStripMenuItem.Font = new System.Drawing.Font("微软雅黑", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.收支明细管理IToolStripMenuItem.Image = global::PersonalFinanceSystem.Properties.Resources._8517911;
            this.收支明细管理IToolStripMenuItem.Name = "收支明细管理IToolStripMenuItem";
            this.收支明细管理IToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.I)));
            this.收支明细管理IToolStripMenuItem.Size = new System.Drawing.Size(333, 32);
            this.收支明细管理IToolStripMenuItem.Text = "收支明细管理(I)...";
            // 
            // homepage
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(11F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1002, 525);
            this.Controls.Add(this.statusStrip1);
            this.Controls.Add(this.toolStrip1);
            this.Controls.Add(this.menuStrip1);
            this.Font = new System.Drawing.Font("宋体", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.MainMenuStrip = this.menuStrip1;
            this.Margin = new System.Windows.Forms.Padding(4);
            this.Name = "homepage";
            this.Text = "个人理财";
            this.Load += new System.EventHandler(this.homepage_Load);
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.toolStrip1.ResumeLayout(false);
            this.toolStrip1.PerformLayout();
            this.statusStrip1.ResumeLayout(false);
            this.statusStrip1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem 系统管理SToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 退出XCtrlXToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 收支管理ToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 添加收支PCtrlPToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 统计查询CCtrlCToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 基本资料ToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 用户管理UCtrlUToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 帮助HToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 关于ACtrlAToolStripMenuItem;
        private System.Windows.Forms.ContextMenuStrip contextMenuStrip1;
        private System.Windows.Forms.FontDialog fontDialog1;
        private System.Windows.Forms.ToolStrip toolStrip1;
        private System.Windows.Forms.ToolStripButton toolStripButton1;
        private System.Windows.Forms.ToolStripButton toolStripButton2;
        private System.Windows.Forms.ToolStripButton toolStripButton3;
        private System.Windows.Forms.ToolStripButton toolStripButton4;
        private System.Windows.Forms.StatusStrip statusStrip1;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel1;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel2;
        private System.Windows.Forms.ToolStripMenuItem 添加收支项目ToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 修改密码ToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 添加收支类别XToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem 收支明细管理IToolStripMenuItem;
    }
}