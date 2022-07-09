package com.qdkjd.lovesports.utils;

import lombok.Data;

/**
 * 分页结果信息
 * @author King
 * Created: 2021-09-12 22:53
 */
@Data
public class PageResult extends Result{
	private Integer pageSize;
	private Integer pageNum;
	private long total;

}
