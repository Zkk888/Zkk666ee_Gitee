import axios from "../axios";

/**
 * 菜单管理
 */

export const saveMenu = (params) => {
  return axios.get('/menu/save', params)
}

export const deleteMenu = (params) => {
  return axios.post('/menu/delete', params)
}

export const loadUserMenuTree = (params) => {
  return axios.get('/menu/loadusermenutree', params)
}

export const loadMenuTree = () => {
  return axios.get('/menu/selectAll')
}

