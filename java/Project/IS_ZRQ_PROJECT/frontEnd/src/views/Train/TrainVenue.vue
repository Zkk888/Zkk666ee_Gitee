<template>
<div style="width:100%">
  <el-container style="with:100%">
    <el-header>
      <el-form inline=true :model="trainForm">
        <el-form-item label="场馆名称:">
          <el-input placeholder="请输入场馆名称"/>
        </el-form-item>
        <el-form-item label="使用情况:">
          <el-dropdown></el-dropdown>
        </el-form-item>
      </el-form>
    </el-header>
    <el-main style="width:100%">
      <el-table :data="tableData">
        <el-table-column prop="$index" label="编号" width="80"/>
        <el-table-column prop="name" label="场馆名称" width="120"/>
        <el-table-column prop="location" label="场馆位置" width="160"/>
        <el-table-column prop="area" label="占地面积" width="100"/>

      </el-table>
    </el-main>
  </el-container>
</div>
  
</template>

<script>
export default {
  data() {
    return {
      tableData: [],
      trainForm:{

      }
    }
  },

  methods: {
    async loadData(){

    }
  }
}
</script>