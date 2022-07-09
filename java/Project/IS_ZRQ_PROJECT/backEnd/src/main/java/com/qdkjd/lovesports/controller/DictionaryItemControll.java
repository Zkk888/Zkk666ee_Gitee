package com.qdkjd.lovesports.controller;

import java.util.List;

import javax.annotation.Resource;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.DictionaryItemModel;
import com.qdkjd.lovesports.model.DictionaryModel;
import com.qdkjd.lovesports.service.DictionaryItemService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

@Controller
@RequestMapping("/dict/")
public class DictionaryItemControll {
  @Resource
  private DictionaryItemService dictionaryItemService;

  @ResponseBody
  @RequestMapping("selects")
  public Result selects(@RequestBody DictionaryItemModel dictionaryItemModel, @RequestBody int pageNum, @RequestBody int pageSize){
    PageInfo<DictionaryItemModel> pageInfo = dictionaryItemService.selects(dictionaryItemModel, pageNum, pageSize);
    return new Result(pageInfo);
  }

  @ResponseBody
  @RequestMapping("selectByCategory")
  public Result selectByCategory(@RequestBody DictionaryModel dictionaryModel){
    List<DictionaryItemModel> models = dictionaryItemService.selectByCategory(dictionaryModel);
    return new Result(models);
  }
}
