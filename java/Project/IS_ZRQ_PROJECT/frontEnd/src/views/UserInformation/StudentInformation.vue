<template>
  <el-container>
    <el-aside>
      <div class="aside-header">
        <span>组织结构</span>
      </div>

      <el-tree show-checkbox node-key="id" style="height:100%"
        :props="defaultProps" :data="orgs"
        :default-expanded-keys="expandKeys">
      </el-tree>
    </el-aside>

    <el-main>
      <el-container>
        <el-header class="right-header">

        </el-header>
        <el-main>
          <el-table :data="tableData">
            <el-table-column type="selections"/>
            <el-table-column prop="" label="学号"/>
            <el-table-column prop="" label="姓名"/>
            <el-table-column prop="" label="性别"/>
            <el-table-column prop="" label="年级"/>
            <el-table-column prop="" label="班级"/>
            <el-table-column label="操作">
              <template #default="scoped">
                <el-button type="primary" size="mini"
                  @click="handleEdit(scoped.row, scoped.$index)">
                  编辑
                </el-button>
                <el-button type="danger" size="mini"
                  @click="handleDelete(scoped.row, scoped.$index)">
                  删除
                </el-button>
              </template>
            </el-table-column>
          </el-table>
        </el-main>
      </el-container>
    </el-main>
  </el-container>
</template>

<script>
import http from '@/api/http'

export default {
  data(){
    return {
      tableData:[],
      orgs: [],
      expandKeys:[],
      defaultProps:{
        children: 'children',
        label: 'name'
      }
    }
  },
  mounted(){
    this.loadTreeData()
  },
  methods: {
    handleEdit(row, index){
      console.log(row)
      console.log(index)
    },
    handleDelete(row, index){
      console.log(row)
      console.log(index)
    },

    async loadTreeData(){
      let _this = this
      let res = await http.org.selectTree()
      _this.orgs = res.data
      let keys = []
      res.data.forEach(x => keys.push(x.id))
      _this.expandKeys = keys;
    },

    async loadStudent(params){
      let _this = this
      let res = await http.student.selects(params)
      _this.tableData = res.data
    }
  }
}
</script>

<style lang="less" scoped>
.aside-header {
  height: 40px;
}
.right-header {
  height: 40px;
  line-height: 40px;
}
</style>