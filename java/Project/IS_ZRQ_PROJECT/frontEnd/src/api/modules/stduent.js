import axios from "../axios";

export function queryStudent(params){
  return axios.get('/student/selects', params)
}

export function insertStudent(params){
  return axios.post('/student/insert', params)
}

export function updateStduent(params){
  return axios.post('/student/update', params)
}

export function deleteStudent(params){
  return axios.post('/student/delete', params)
}