<template>
  <el-container class="container">
    <el-header height="30">
      <div style="float: right">
        <el-button
          type="primary"
          icon="el-icon-add"
          size="small"
          @click="handleAdd"
          >添加</el-button
        >
        <el-button
          type="dange"
          icon="el-icon-delete"
          size="small"
          @click="handleDelete"
          >删除</el-button
        >
      </div>
    </el-header>
    <el-main>
      <el-table
        :data="clubData"
        :row-style="{ height: '20px' }"
        :cell-style="{ padding: '0' }"
        :header-cell-style="{
          color: '#fff',
          background: '#00bfbf',
          height: '20px',
          padding: '0',
        }"
      >
        <el-table-column type="selection" width="120" align="center" />
        <el-table-column prop="name" label="俱乐部名称" />
        <el-table-column label="操作">
          <template #default="scoped">
            <el-button
              type="primary"
              size="small"
              @click="handleEdit(scoped.row, scoped.$index)"
              >编辑</el-button
            >
            <el-button
              type="danger"
              size="small"
              @click="handleDeleteRow(scoped.row)"
              >删除</el-button
            >
          </template>
        </el-table-column>
      </el-table>
    </el-main>
  </el-container>

  <el-dialog
    :data="scoped"
    :title="俱乐部编辑"
    v-model="dialogVisible"
    width="500px"
    @close="handleDialogClosed"
  >
    <el-form :model="clubForm"  size="small" ref="clubForm" label-width="120">
      <el-form-item label="序号:">
        <el-input-number
          v-model="clubForm.orderNo"
          autocomplete="off"
          clearable
        />
      </el-form-item>
      <el-form-item label="俱乐部名称:">
        <el-input
          v-model="clubForm.name"
          autocomplete="off"
          clearable
          placeholder="请输入俱乐部名称"
        />
      </el-form-item>
      <el-form-item label="运动项目">
        <el-select v-model="clubForm.sports" placeholder="请选择运动项目">
          <el-option v-for="item in sportData"
            :key="item.id" :label="item.name" :value="item.code"/>
        </el-select>
      </el-form-item>

      <el-form-item label="图标:">
        <el-upload
          class="upload-demo"
          action="https://jsonplaceholder.typicode.com/posts/"
          :on-preview="handlePreview"
          :on-remove="handleRemove"
          
        >
          <el-button size="small" type="primary">点击上传</el-button>
        </el-upload>
      </el-form-item>

      <el-form-item v-model="clubForm.isMain" label="体育联盟专属:">
        <el-switch v-model="clubForm.isMain" on-value="是" off-value="否" />
      </el-form-item>
      <el-form :model1="orgForm" :model2="teacherForm" size="small" ref="orgForm" label-width="120">
        <el-form-item  label="管理员:">
          <el-select v-model="orgForm" placeholder="请选择组织结构" >
            <el-menu>
              <org-tree v-for="item in orgForm" :key="item.id" :menu="item.code"/>
            </el-menu>
          </el-select>
          <el-select v-model="teacherForm" placeholder="请选择管理员">
            <el-option
              v-for="item in teacherData"
              :key="item.user_id"
              :label="item.name"
              :value="item.code"/>
          </el-select>
        </el-form-item>
      </el-form>
      <el-form-item>
        <editor></editor>
      </el-form-item>
      <el-form-item>
        <el-button type="primary" @click="handleCommit">提交</el-button>
      </el-form-item>
    </el-form>
  </el-dialog>
</template>

<script>
import http from "@/api/http";
import Editor from "@/components/Editor.vue";
import OrgTree from "@/components/OrgTree.vue"

export default {
  components: { 
    Editor,
    OrgTree
   },
 
  data() {
    return {
      clubForm: {},
      clubData: [],
      sportData:[],
      orgForm:{},
      orgData:[],
      teacherForm:{},
      teacherData:[],
      dialogVisible: false,
    };
  },
  mounted() {
    this.loadData1();
    this.loadData2();
    this.loadData3();
  },
  methods: {
   async loadData1() {
      let _this = this;
      let res = await http.club.selectAll();
      _this.clubData = res.data.list;

      res = await http.dict.load({code:'sports'})
      _this.sportData = res.data;
    },
    async loadData2(){
      let ___this = this;
      let ress = await http.org.selectTree();
       ___this.orgData = ress.data;
    },
    async loadData3(){
      let ____this = this;
      let resss = await http.teacher.selects();
      ____this.teacherData = resss.data;
    },
    handleEdit(row, index){
      console.log(index)
      this.clubForm = row;
      this.orgForm = row;
      this.teacherForm = row;
      this.dialogVisible = true;
    },
    handleAdd() {
      this.dialogVisible = true;
    },
    // handleEdit(row, index) {
    //   let __this = this;
    //   __this.clubForm = __this.clubData[index];
    //   __this.orgForm = __this.orgData[0];
    //   __this.teacherForm = __this.teacherData[index];
    //   this.dialogVisible = true;
    // },

    handleDeleteRow(row) {
      console.log(row);
    },
    handleDelete() {},
    handleDialogClosed() {
      this.dialogVisible = true;
    },
    handleRemove(file, fileList) {
      console.log(file, fileList);
    },
    handlePreview(file) {
      console.log(file);
    },
  },
};
</script>

<style lang="less">
</style>