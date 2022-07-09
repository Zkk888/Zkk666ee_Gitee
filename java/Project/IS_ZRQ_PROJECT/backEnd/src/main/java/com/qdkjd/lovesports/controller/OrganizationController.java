package com.qdkjd.lovesports.controller;

import com.alibaba.fastjson.JSON;
import com.qdkjd.lovesports.model.OrganizationModel;
import com.qdkjd.lovesports.service.OrganizationService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;
import java.util.List;

/**
 * @author King
 * Created: 2021-09-12 16:41
 */
@Controller
@RequestMapping("/org/")
public class OrganizationController {
    @Resource
    private OrganizationService organizationService;

    @ResponseBody
    @RequestMapping("selectAll")
    public Result selectAll(){
        List<OrganizationModel> models = organizationService.selectAll();

        return new Result(models);
    }

    @ResponseBody
    @RequestMapping("selectTree")
    public Result selectTree(){
        List<OrganizationModel> models = organizationService.selectTree();
        return new Result(models);
    }

    @ResponseBody
    @RequestMapping("update")
    public Result update(@RequestBody OrganizationModel organizationModel){
        return Result.success(JSON.toJSONString(organizationModel));
    }
}
