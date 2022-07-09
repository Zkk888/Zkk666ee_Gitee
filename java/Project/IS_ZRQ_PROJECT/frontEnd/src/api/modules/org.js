import axios from "../axios";

export const selectAll= () =>{
  return axios.get('/org/selectAll')
}

export const selectTree= () =>{
  return axios.get('/org/selectTree')
}