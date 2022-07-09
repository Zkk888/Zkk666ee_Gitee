##文件压缩

```java
import java.io.*;

public class fileZip {
    public static void zipFile(String srcFile, String dstFile) {
        OutputStream os = null;
        ObjectOutputStream oos = null;//以对象流的方式输出
        FileInputStream is = null;
        //在外面设置好处是便于在try—catch外close文件
        try {
            is = new FileInputStream(srcFile);
            byte[] b = new byte[is.available()];
            is.read(b);//用is读文件到byte数组中
            byte[] huffmanBytes = huffmanZip(b);
            os = new FileOutputStream(dstFile);
            oos= new ObjectOutputStream(os);
            //前面是把is和byte数组关联将文件读入到数组中
            //这里是os和对象流关联，将压缩后的文件以对象流的方式输出到指定目录中
            oos.writeObject(huffmanBytes);
            oos.writeObject(huffmanCodes);
        }catch(Exception e){
            System.out.println(e.getMessage());
        }finally {
            try {
                is.close();
                os.close();
                oos.close();
            }catch (Exception e){
                System.out.println(e.getMessage());
            }
        }
    }
}
```