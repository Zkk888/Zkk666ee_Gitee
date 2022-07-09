<template>
  <el-container class="layout-container">
    <el-header class="header">
      <!--头部区域-->
      <!-- <head-bar></head-bar> -->
    </el-header>

    <el-container>
      <el-aside class="aside" width="200px">
        <nav-bar class="aside-menu"></nav-bar>
      </el-aside>
      <el-main>
        <main-content></main-content>
      </el-main>
    </el-container>
  </el-container>
</template>

<script>
// import OrgTree from '../components/OrgTree.vue'
// import HeadBar from './HeadBar.vue'
// @ is an alias to /src
import MainContent from './MainContent.vue'
import NavBar from './NavBar.vue'
// import http from '@/api/http'

export default {
  name: 'Home',
  components: {
    // HeadBar,
    NavBar,
    MainContent
    // OrgTree,
  },
  data(){
    return{
      // orgTreeData:[]
    }
  },
  created(){
    // http.org.selectAll().then(res => {
    //   console.log("orgTree")
    //   console.log(res.data)
    //   this.orgTreeData = res.data;
    // })
  }
}
</script>

<style lang="less">
.layout-container {
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;
}
.aside {
  background: #b3c0ff;
  text-align: left;
  .aside-menu {
    height: 100%;
  }
}
.header {
  background-color: #b3c0d1;
  color: var(--el-text-color-primary);
  line-height: 60px;
  height: 60px;
}
</style>
