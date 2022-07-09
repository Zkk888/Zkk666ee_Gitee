##数据解压
将压缩得到的byte数组转int再转string<br/>
补高位（改符号位），取补码<br/>
decode先for循环转换成二进制，再对照压缩形成的编码表(调换后的编码表)解压

压缩和解压返回的都是byte[],好处就是可对任何二进制文件操作
(Byte是数据类型Map<Byte>,List<Byte>:::byte是基本数据类型字节byte[])

```java
import java.util.*;
import java.util.jar.Attributes;

//补高位的意思是使位数大于等于8，再在后面取后8位，
//取补码就是取补码
//老师意思是最后一位不用补高位，但是如果是0开头还得补到原来未压缩时的位数
public class Huffmancode {
    private static String byteToBitString(boolean flag, byte b) {
        int temp = b;
        if (flag) {
            temp |= 256;//补高位，用flag设置一个条件  1 0000 0000 | 0000 0001 => 1 0000 0001
        }//具体条件在后面解压方法中设置
        String str = Integer.toBinaryString(temp);//取补码没条件，谁都得取
        if (flag) {
            return str.substring(str.length() - 8);
        } else {
            return str;        //
        }
    }

    private static byte[] decode(Map<Byte, String> huffmanCodes, byte[] huffmanBytes) {
        StringBuilder stringBuilder = new StringBuilder();
        for (int i = 0; i < huffmanBytes.length; i++) {
            byte b = huffmanBytes[i];
            boolean flag = (i == huffmanBytes.length - 1);//(经典用lenth-n)即取后n位
            stringBuilder.append(byteToBitString(!flag, b));
        }
        Map<String, Byte> map = new HashMap<String, Byte>();
        for (Map.Entry<Byte, String> entry : huffmanCodes.entrySet()) {
            map.put(entry.getValue(), entry.getKey());
            //!!!!!映射输入流！！！！用来提取映射的键和值！！！！
        }
//___________________________________________________________
        //先创建一个列表，对照调转后的编码表将对应二进制的字符放入list中
        //再将list中的字符放入byte[]中；
        List<Byte> list = new ArrayList<>();
        for (int i = 0; i < stringBuilder.length(); ) {//没有i++；（简单匹配字符串）
            int count = 1;
            boolean flag = true;
            Byte b = null;
            while (flag) {
                String key= stringBuilder.substring(i,i+count);
                b= map.get(key);
                if(b==null){
                    count++;
                }else {
                    flag= false;
                }
            }
            list.add((b));
            i+=count;
        }
        byte[] b= new byte[list.size()];
        for(int i = 0;i<b.length;i++){
            b[i]= list.get(i);
        }
        return b;

    }

}
```