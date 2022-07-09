import axios from "../axios";

export const selectAll = () => {
  return axios.get("/club/selectAll")
}

export const selects = (params) => {
  return axios.get("/club/selects", params);
}

export const insert = (params) => {
  return axios.post("/club/insert", params)
}

export const update = (params) => {
  return axios.post("/club/update", params)
}

export const del = (params) => {
  return axios.delete("/club/delete", params)
}