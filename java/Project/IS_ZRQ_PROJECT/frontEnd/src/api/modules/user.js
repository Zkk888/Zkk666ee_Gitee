import axios from "../axios";

/**
 * 用户管理
 */

export const findPermissions = (params) => {
  return axios.get('/user/findpermissions', params)
}