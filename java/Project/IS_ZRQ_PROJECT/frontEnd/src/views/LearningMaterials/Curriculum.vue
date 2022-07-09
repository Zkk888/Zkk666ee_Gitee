<template>
  <el-container style="width:100%">
    <el-header>
      <el-row type="flux" justify="end">
        <el-form>
          <el-form-item>
            <el-button type="primary" size="mini" icon="el-icon-add"
              @click="handleAdd">增加</el-button>
            <el-button type="danger" size="mini" icon="el-icon-delete"
              @click="handleDeleteRow">删除</el-button>
          </el-form-item>
        </el-form>
      </el-row>
    </el-header>

    <el-main style="width:100%">
      <el-table :data="tableData" :header-cell-style="tableHeaderColor" stripe
        style="width:100%">
        <el-table-column type="selection" min-width="10%"/>
        <el-table-column prop="name" label="名称" min-width="40%"/>
        <el-table-column prop="classifyId" hidden/>
        <el-table-column prop="classifyName" label="分类" min-width="20%"/>
        <el-table-column prop="classlength" label="课程时长" min-width="20%"/>
        <el-table-column prop="cridti" label="学分" min-width="20%"/>
        <el-table-column label="操作" min-width="50%">
          <template #default="scope">
            <el-button type="primary" size="mini" icon="el-icon-edit"
              @click="handleEdit(scope.row, scope.$index)">编辑</el-button>
            <el-button type="danger" size="mini" icon="el-icon-delete"
              @click="handleDelete(scope.row, scope.$index)">删除</el-button>
          </template>
        </el-table-column>
      </el-table>
    </el-main>
  </el-container>

  <el-dialog title="课程编辑" v-model="dialogVisible" 
    :before-close="handleClose">
    <el-form :model="editForm">
      <el-form-item label="课程名称:">
        <el-input v-model="editForm.name" autocomplete="off"/>
      </el-form-item>
      <el-form-item label="课程分类:">
        <el-select v-model="classifyId" placeholder="请选择课程分类">
          <el-option v-for="item in classData" :key="item.classId"
            :label="item.name" :value="item.id">
          </el-option>
        </el-select>
      </el-form-item>
      <el-form-item label="课程时长:">
        <el-input-number v-model="editForm.classlength" aria-autocomplete="off"/>
      </el-form-item>
      <el-form-item label="课程学分:">
        <el-input-number v-model="editForm.cridti" aria-autocomplete="off"/>
      </el-form-item>
    </el-form>

    <div class="dialog-footer">
      <el-button type="primary" size="small" @click="dialogVisible = false;updateRow()">确定</el-button>
      <el-button type="primary" size="small" @click="dialogVisible = false">取消</el-button>
    </div>
  </el-dialog>
</template>

<script>
export default {
  data() {
    return {
      tableData: [{
        name:"ssss",
        classifyName: "djfklsajf",
        cridti: 2,
        classlength: 20
      }],
      dialogVisible: false,
      editForm: {
        id: '',
        orgId: '',
        name: '',
        classifyId: '',
        classifyName:'',
        classlength:'',
        cridti: 0
      }
    }
  },
  methods: {
    handleAdd(){

    },

    handleDeleteRow(){

    },

    handleEdit(row, index){
      this.editForm = row
      this.dialogVisible = true

      console.log(index)
    },

    handleDelete(row, index) {
      console.log(row)
      console.log(index)
    },

    handleClose(){

    },

    updateRow(){
      this.$message({
        message: JSON.stringify(this.editForm)
      })
    },
    // //设置表格行的样式
    // tableRowStyle(){
    //     return 'background-color:pink;font-size:15px;'
    // },
    //设置表头行的样式
    tableHeaderColor(){
        return 'background-color:lightblue;color:#fff;font-wight:500;font-size:20px;text-align:center'
    }
  }
}
</script>
<style lang="less" scoped>
.el-header {
  height: 40px;
}
</style>