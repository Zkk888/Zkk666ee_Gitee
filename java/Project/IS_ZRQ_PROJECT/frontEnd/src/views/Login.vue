<template>
  <el-button type="primary" size="large" @click="test()">测试</el-button>
</template>

<script>
export default {
  data(){
    return{
      cs:''
    }
  },
  mounted(){

  },
  created(){
    //this.cs = document.cookie.toString()
  },
  methods: {
    test(){
      
      //alert(document.cookie.toString())
      //alert(this.cs)
      // const userInfo = window.android.getUserInfo()
      // alert(userInfo)
    }
  }
}
</script>