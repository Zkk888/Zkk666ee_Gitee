package com.qdkjd.lovesports.utils;

import lombok.Data;

/**
 * @author King
 * Created: 2021-09-04 20:33
 */
@Data
public class Result {
	private int code;
	private String msg;
	private Object data;

	public Result(){

	}

	public Result(int code){
		this.code = code;
	}

	public Result(Object data){
		this.code = ResultState.SUCCESS;
		this.data = data;
	}

	public Result(int code, String msg){
		this.code = code;
		this.msg = msg;
	}

	public Result(String msg){
		this.code = ResultState.FAIL;
		this.msg = msg;
	}

	public static Result success(String msg){
		return new Result(ResultState.SUCCESS, msg);
	}

	public static Result success(){
		return new Result(ResultState.SUCCESS);
	}
}
