import axios from "axios";

export const selects = () =>{
  return axios.get("/teacher/selects")
}

export const insert = (params) =>{
  return axios.post("/teacher/insert",params)
}

export const update = (params) => {
  return axios.post("/teacher/update",params)
}

export const del = (params) => {
  return axios.delete("/teacher/delete",params)
}