import axios from "../axios";

export const selects = (params) => {
  return axios.post("/dict/selects", params)
}

export const selectByCategory = (params) => {
  return axios.post("/dict/selectByCategory", params)
}

export const insert = (params) => {
  return axios.post("/dict/insert", params)
}