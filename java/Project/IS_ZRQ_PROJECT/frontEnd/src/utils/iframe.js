import {baseUrl} from '@/utils/global'
/**
 * 嵌套页面URL地址
 * @param {*} url 
 * @returns 
 */
export function getIFramePath(url){
  let frameUrl = '';
  if(/^iframe:.*/.test(url)){
    frameUrl = url.replace('iframe:', '');
  }else if(/^http[s]?:\/\/.*/.test(url)){
    frameUrl = url.replace('http://', '');
    if(frameUrl.indexOf(":") != -1){
      frameUrl = frameUrl.substr(frameUrl.lastIndexOf(":") + 1)
    }
  }

  return frameUrl
}

/**
 * 嵌套页面路由路径
 * @param {*} url 
 */
export function getIFrameUrl(url){
  let frameUrl = ''
  if(/^iframe:.*/.test(url)) {
    frameUrl = baseUrl + url.replace('iframe:', '')
  } else if(/^http[s]?:\/\/.*/.test(url)) {
    frameUrl = url
  }
  return frameUrl
}