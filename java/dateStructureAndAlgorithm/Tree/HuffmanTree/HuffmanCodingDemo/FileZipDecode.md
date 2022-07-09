##文件解压

```java
import java.io.*;
import java.util.HashMap;
import java.util.Map;

public class unZipFile {
    public static void unZipFile(String zipFile, String desFile) {
        InputStream is = null;
        ObjectOutputStream ois = null;//以对象流的方式读取压缩文件
        OutputStream os = null;
        try {
            is = new FileInputStream(zipFile);
            ois = new ObjectOutputStream(is);//文件流关联对象流不用is.available,用输入流创建数组要用available
//___________________________________________________________________________________
            byte[] huffmanBytes = (byte[]) ois.readObject();
            Map<Byte, String> huffmanCodes = (Map<Byte, String>) ois.readObject();
            //对象流读取文件的好处，为什么用对象流读取
            //因为对象流可以分别读取压缩文件中不同类型的文件
//____________________________________________________________________________________
            byte[] bytes = decode(huffmanCodes, huffmanBytes);
            os = new FileOutputStream(desFile);
            os.write(bytes);
        }catch (Exception e){
            System.out.println(e.getMessage());
        }finally {
            try{
                is.close();
                ois.close();
                os.close();
            }catch (Exception e){
                System.out.println(e.getMessage());
            }
        }
    }
//huffmanBytes:是压缩后的byte[]数组
//huffmanCodes:是对应压缩的编码表
}
```