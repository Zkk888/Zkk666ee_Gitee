package com.util;

public class PageHelper {
	//分页的功能 需要哪些数据？
	         
	private int pageNo;//页码
	private int pageSize;//页容量
	private int dataCount;//数据总条数
	private int pageCount;//总页数
	public int getPageNo() {
		return pageNo;
	}
	public void setPageNo(int pageNo) {
		this.pageNo = pageNo;
	}
	public int getPageSize() {
		return pageSize;
	}
	public void setPageSize(int pageSize) {
		this.pageSize = pageSize;
	}
	public int getDataCount() {
		return dataCount;
	}
	public void setDataCount(int dataCount) {
		this.dataCount = dataCount;
	}
	
	
	
	
	
	/**
	 * 因为一共多少页不能设置数据 只能根据实际的情况来获取
	 * 也就是  数据总条数/每页容量   能够取整的  直接计算   除法 
	 * 不能取整的   总页数+1
	 * @return
	 */
	public int getPageCount() {
		if(this.getDataCount()%this.getPageSize()==0) {
			this.pageCount=this.dataCount/this.pageSize;
		}else {
			this.pageCount=this.dataCount/this.pageSize+1;
		}
		return pageCount;
	}
	public void setPageCount(int pageCount) {
		this.pageCount = pageCount;
	}
	
}
