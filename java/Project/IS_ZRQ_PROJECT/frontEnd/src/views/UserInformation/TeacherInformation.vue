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
            <el-table-column type="selection"/>
            <el-table-column prop="jobNumber" label="工号"/>
            <el-table-column prop="name" label="姓名"/>
            <el-table-column prop="sex" label="性别"/>
            <el-table-column label="操作">
              <template #default="scope">
                <el-button type="primary" size="mini" 
                  @click="handleEdit(scope.row, scope.$index)">编辑</el-button>
                <el-button type="danger" size="mini"
                  @click="handleDelete(scope.row, scope.$index)">删除</el-button>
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
  data() {
    return {
      tableData:[],
      orgs: [],
      expandKeys:[],
      defaultProps: {
        children: 'children',
        label: 'name'
      }
    }
  },
  mounted() {
    this.loadData()
  },
  methods: {
    async loadData(){
      let _this = this;
      let res = await http.org.selectTree();
      _this.orgs = res.data
      let keys = []
      res.data.forEach(x => keys.push(x.id))
      _this.expandKeys = keys;
    }
  }
}
</script>

<style lang="less" scoped>
// .layout-container {
//   // height: 100%;
// }
.aside-header {
  height: 40px;
}
.right-header {
  height: 40px;
  line-height: 40px;
}
</style>