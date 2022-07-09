package utils;

/**
 *分页必要条件
 * 数据总条数
 * 每页显示多少条
 * 总页数
 */
public class PageUtil {
    private int dataCount;//总条数
    private int pageSize;//页容量
    private int pageNo;//页码


    private int pageCount;//总页数

    public int getPageCount() {
        if(dataCount % pageSize == 0){
            this.pageCount = dataCount/pageSize;
        }else {
            this.pageCount = dataCount/pageSize + 1;
        }
        return pageCount;
    }

    public void setPageCount(int pageCount) {
        this.pageCount = pageCount;
    }





    public int getDataCount() {
        return dataCount;
    }



    public int getPageSize() {
        return pageSize;
    }

    public int getPageNo() {
        return pageNo;
    }

    public void setDataCount(int dataCount) {
        this.dataCount = dataCount;
    }



    public void setPageSize(int pageSize) {
        this.pageSize = pageSize;
    }

    public void setPageNo(int pageNo) {
        this.pageNo = pageNo;
    }
}
