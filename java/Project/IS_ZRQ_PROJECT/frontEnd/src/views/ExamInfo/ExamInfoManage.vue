<template>
  <span>ExamInfoManage</span>
  <el-button type="primary" @click="test()">测试</el-button>
</template>

<script>
export default {
  methods: {
    test(){
      document.location = "js://logout";
    }
  }
}
</script>