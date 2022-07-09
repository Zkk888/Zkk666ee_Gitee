import axios from "../axios";

export const selects = (params) => {
  return axios.post('/event/selects', params)
}

export const insert = (params) => {
  return axios.post("/event/insert", params)
}

export const update = (params) => {
  return axios.post("/event/update", params)
}

export const del = (params) => {
  return axios.post("/event/delete", params)
}
