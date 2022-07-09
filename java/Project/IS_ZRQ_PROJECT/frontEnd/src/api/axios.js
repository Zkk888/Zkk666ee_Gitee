import axios from "others/Project/IS_ZRQ_PROJECT/frontEnd/src/api/axios";
// import router from '../router'

axios.defaults.baseURL = 'http://localhost:8090'
axios.defaults.withCredentials = true
axios.defaults.headers['X-Requsted-With'] = 'XMLHTTPRequest'
// axios.defaults.headers.token = localStorage.getItem('token') || ''
axios.defaults.headers.post['Content-Type'] = 'application/json'
axios.defaults.timeout = 10000;

axios.interceptors.response.use(response =>{
  // if (typeof response.data !== 'object'){
  //   this.$message({
  //     message: '服务端异常',
  //     type: 'error'
  //   });

  //   //服务端异常
  //   return Promise.reject(response);
  // }

  if (response.data.code !== 200){
    if (response.data.message){
      //显示错误提示
      this.$message({
        message: response.data.message,
        type: 'error'
      })
    }

    // if (response.data.code === 416){
    //   router.push({path: '/login'})
    // }

    return Promise.reject(response.data);
  }

  return Promise.resolve(response.data);
})

export default axios