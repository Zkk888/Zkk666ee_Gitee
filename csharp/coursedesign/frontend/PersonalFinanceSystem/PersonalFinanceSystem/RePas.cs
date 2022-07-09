using MySql.Data.MySqlClient;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace PersonalFinanceSystem
{
    public partial class RePas : Form
    {
        public RePas()
        {
            InitializeComponent();
        }

        private void button1_Click(object sender, EventArgs e)
        {

            #region 连接数据库
            //定义连接字符串
            string connStr = "Database=billmanagement;Data Source=127.0.0.1;port=3306;User Id=root;Password=zjr";
            MySqlConnection conn = new MySqlConnection(connStr);//创建Connection对象
            conn.Open();//打开数据库
            #endregion
            string opas = textBox1.Text;
            string npas = textBox2.Text;
            string id = textBox3.Text;
            string sqlSel = "select count(*) from userbill where username = '" + id + "'and userpassword = '" + opas + "'";
            MySqlCommand mySqlCommand = new MySqlCommand(sqlSel,conn);
            if (Convert.ToInt32(mySqlCommand.ExecuteScalar()) > 0)
            {
                if (opas != npas)
                {
                    bool ismatch = Regex.IsMatch(npas.Trim(), @"^(?=.*[0-9].*)(?=.*[A-Z].*)(?=.*[a-z].*).{6,8}$");
                    if (ismatch)
                    {
                        string sqlUpd = "update userbill set userpassword ='" + npas + "' where username ='" + id + "'";
                        mySqlCommand = new MySqlCommand(sqlUpd, conn);
                        mySqlCommand.ExecuteNonQuery();
                        MessageBox.Show("修改成功");
                        this.Close();
                    }
                    else
                    {
                        MessageBox.Show("新密码格式有误，请重新输入");
                    }

                   
                }
                else
                {
                    MessageBox.Show("新密码不可与原密码重复，请重新输入");
                }
            }
        }

        private void button2_Click(object sender, EventArgs e)
        {
            this.Close();
        }

        private void textBox1_TextChanged(object sender, EventArgs e)
        {

        }

        private void textBox2_TextChanged(object sender, EventArgs e)
        {

        }

        private void RePas_Load(object sender, EventArgs e)
        {

        }

        private void textBox3_TextChanged(object sender, EventArgs e)
        {

        }
    }
}
