package com.qdkjd.lovesports.config;

import org.springframework.context.annotation.Configuration;
import org.springframework.web.servlet.config.annotation.CorsRegistry;
import org.springframework.web.servlet.config.annotation.WebMvcConfigurationSupport;

/**
 * @author King
 * Created: 2021-09-07 8:41
 */
@Configuration
public class WebMvcConfig extends WebMvcConfigurationSupport {
	@Override
	protected void addCorsMappings(CorsRegistry registry) {
		registry.addMapping("/**")
				//是否运行证书(cookies)
				.allowCredentials(true)
				//设置允许跨域请求的域名
				.allowedOriginPatterns("*")
				//设置允许的方法
				.allowedMethods("*");
	}
}
