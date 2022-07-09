<template>
  <div>
    <org-tree/>
    <el-container>
      <el-header>
        <el-form size="mini" :inline="true" v-model="queryForm">
          <el-form-item label="学号:">
            <el-input v-model="queryForm.studentNumber" placeholder="请输入学号"/>
          </el-form-item>
          <el-form-item label="姓名:">
            <el-input v-model="queryForm.name" placeholder="请输入姓名"/>
          </el-form-item>
          <el-form-item>
            <el-button type="primary" size="small" icon="el-icon-search">查询</el-button>
          </el-form-item>
          <el-form-item>
            <template>
              <el-button type="primary" size="small" @click="handleAdd">增加</el-button>
              <el-button type="danger" size="small" icon="el-icon-delete" plain @click="handleDelete">删除</el-button>
              <el-button type="primary" size="small" plain @click="handleImport">导入</el-button>
              <el-button type="primary" size="small" plain @click="handleExport">导出</el-button>
            </template>
          </el-form-item>
        </el-form>
      </el-header>
      <el-main>
        <el-table>
          <el-table-column type="selection" width="50" align="center"/>
          <el-table-column prop="studentNumber" label="学号" width="120"/>
          <el-table-column prop="name" label="姓名" width="160"/>
          <el-table-column prop="sex" label="性别" width="80"/>
          <el-table-column prop="grade" label="年级" width="100"/>
          <el-table-column prop="classes" label="班级" width="100"/>
          <el-table-column label="操作" fixed="right" width="160">
            <template #default="scoped">
              <el-button type="primary" size="mini" @click="handleEdit(scoped.row, scoped.$index)">编辑</el-button>
              <el-button type="danger" size="mini" @click="handleDeleteRow(scoped.row, scoped.$index)">删除</el-button>
            </template>
          </el-table-column>
        </el-table>
      </el-main>
    </el-container>
  </div>
</template>

<script>
export default {
  data(){
    return {
      studentForm:{
        studentNumber: '',
        name: ''
      }
    }
  },
  methods: {
    handleQuery(){

    },
    handleAdd(){

    },
    handleDelete(){

    },
    handleImport(){

    },
    handleExport(){

    },
    handleEdit(row, index){

      console.log(row)
      console.log(index)
    },
    handleDeleteRow(row, index){

      console.log(row)
      console.log(index)
    }
  }
}
</script>