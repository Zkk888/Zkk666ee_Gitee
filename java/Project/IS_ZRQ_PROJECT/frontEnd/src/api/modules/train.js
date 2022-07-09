import axios from "../axios";


export const selects = (params) => {
  return axios.post("/train/selects", params);
}

export const selectAll = () => {
  return axios.post("/train/selectAll/");
}


export const insert = (params) => {
  return axios.post("/train/insert/", params)
}

export const update = (params) => {
  return axios.post("/train/update/",params) 
}

export const del = (params) => {
  return axios.post("/train/delete/", params)
}