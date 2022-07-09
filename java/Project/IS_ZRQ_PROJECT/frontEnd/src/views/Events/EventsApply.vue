<template>
  <el-scrollbar height="100%">
    <p v-for="item in 20" :key="item" class="scrollbar-demo-item"></p>
    <el-container class="container">
      <el-header height="30">
        <div style="float: right">
          <el-button
            type="primary"
            icon="el-icon-add"
            size="small"
            @click="handleAdd()"
            >赛事申请</el-button
          >
          <!--        <el-button type="dange" icon="el-icon-delete" size="small" @click="handleDelete">删除</el-button>-->
        </div>
      </el-header>

      <el-main>
        <el-table
          :data="eventData"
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
          <el-table-column prop="matchType" label="赛事类别" />
          <el-table-column prop="matchName" label="赛事名称" />
          <el-table-column prop="startTime" label="报名时间" />
          <el-table-column prop="matchStartTime" label="比赛时间" />
          <el-table-column prop="ifApply" label="申请状态" />
          <el-table-column label="操作">
            <template #default="scoped">
              <el-button
                type="primary"
                size="small"
                @click="handleEdit(scoped.row, scoped.$index)"
                >编辑</el-button
              >
              <!-- <el-button type="primary" size="small" @click="handleAdd()"
              >编辑</el-button> -->
              <el-button
                type="danger"
                size="small"
                @click="handleDeleteRow(scoped.row)"
                >删除</el-button
              >
            </template>
          </el-table-column>
        </el-table>


        <el-pagination
          class="fy"
          layout="prev, pager, next"
          @current-change="handleCurrentChanged"
          :total="total"
          :current-page="pageNum"
          :page-size="pageSize"
          background
        >
        </el-pagination>
      </el-main>
    </el-container>
  </el-scrollbar>

  <el-dialog
    :title="俱乐部编辑"
    v-model="dialogVisible1"
    width="500px"
    @close="handleDialogClosed"
  >
    <el-form :model="clubForm" size="small" ref="clubForm" label-width="120">
      <el-form-item label="赛事名称:">
        <el-input
          v-model="clubForm.name"
          autocomplete="off"
          clearable
          placeholder="大赛"
        />
      </el-form-item>

      <el-form-item label="队伍数量:">
        <el-input-number v-model="clubForm.id" autocomplete="off" clearable />
      </el-form-item>

      <el-form-item v-model="icon" label="赛事图片:">
        <el-upload
          class="avatar-uploader"
          action="https://jsonplaceholder.typicode.com/posts/"
          :show-file-list="false"
          :on-success="handleAvatarSuccess"
          :before-upload="beforeAvatarUpload"
        >
          <img v-if="imageUrl" :src="imageUrl" class="avatar" />
          <i v-else class="el-icon-plus avatar-uploader-icon"></i>
        </el-upload>
      </el-form-item>

      <el-form-item v-model="icon" label="宣传图片:">
        <el-upload
          class="avatar-uploader"
          action="https://jsonplaceholder.typicode.com/posts/"
          :show-file-list="false"
          :on-success="handleAvatarSuccess"
          :before-upload="beforeAvatarUpload"
        >
          <img v-if="imageUrl" :src="imageUrl" class="avatar" />
          <i v-else class="el-icon-plus avatar-uploader-icon"></i>
        </el-upload>
      </el-form-item>

      <el-form-item label="注意事项:">
        <el-input
          v-model="textarea"
          :rows="3"
          type="textarea"
          placeholder="Please input"
        />
      </el-form-item>

      <el-form-item v-model="clubForm.isMain" label="体育联盟专属:">
        <el-switch v-model="clubForm.isMain" on-value="是" off-value="否" />
      </el-form-item>
      <el-form-item v-model="clubForm.mangerId" label="管理员:">
        <el-select placeholder="请选择组织结构" />
        <el-select placeholder="请选择管理员" />
      </el-form-item>
      <el-form-item>
        <editor></editor>
      </el-form-item>
      <el-form-item>
        <el-button type="primary" @click="handleCommit">提交</el-button>
      </el-form-item>
    </el-form>
  </el-dialog>

  <el-dialog
    :title="赛事申请"
    v-model="dialogVisible2"
    width="500px"
    @close="handleDialogClosed"
  >
    <el-form :model="clubForm" size="small" ref="clubForm" label-width="120">
      <el-form-item label="赛事类别:">
        <el-input
          v-model="clubForm.name"
          autocomplete="off"
          clearable
          placeholder="大赛"
        />
      </el-form-item>
      <el-form-item label="赛事名称:">
        <el-input
          v-model="clubForm.name"
          autocomplete="off"
          clearable
          placeholder="大赛"
        />
      </el-form-item>
      <div class="block">
        <span class="demonstration"></span>
        <el-form-item label="报名日期:">
          <el-date-picker
            v-model="value2"
            type="datetimerange"
            start-placeholder="Start Date"
            end-placeholder="End Date"
            :default-time="defaultTime2"
          >
          </el-date-picker>
        </el-form-item>
      </div>
      <div class="block" size="mini">
        <span class="demonstration"></span>
        <el-form-item label="比赛日期:">
          <el-date-picker
            v-model="value2"
            type="datetimerange"
            start-placeholder="Start Date"
            end-placeholder="End Date"
            :default-time="defaultTime2"
          >
          </el-date-picker>
        </el-form-item>
      </div>
       <el-form-item>
        <el-button type="primary" @click="handleSubmmit()">申请</el-button>
      </el-form-item>
    </el-form>
  </el-dialog>
</template>


<script>
import http from "@/api/http";
//import Editor from '@/components/Editor.vue';
export default {
  components: {},
  data() {
    return {
      eventData: [],
      clubForm: {},
      dialogVisible1: false,
      dialogVisible2: false,
      tableData: [],
      total:1000,
      pageSize:10,
      pageNum:1,
      istag: true,
    };
  },
  mounted() {
    this.loadData();
  },
  methods: {
    // async loadData() {
    //   let _this = this;
    //   let res = await http.event.selectAll();
    //   _this.eventData = res.data.list;
    // },
    switchChange(){
      this.istag = !this.istag ;    
    },
    handleCurrentChanged(val){
      this.pageNum = val
      this.loadData()
    },
    created:function(){
      this.total=this.tableData.length;
    },
    async loadData() {
      let _this = this;
      let res = await http.event.selects({pageNum: _this.pageNum, pageSize: _this.pageSize});

      _this.eventData = res.data.list;
      _this.total = res.data.total;
    },
 
    handleAdd() {
      this.dialogVisible2 = true;
    },
    handleEdit(row, index) {
      console.log(row);
      console.log(index);
      this.dialogVisible1 = true;
    },
    handleCommit(row){
      this.dialogVisible1=false,
      http.event.update(row),
      alert("编辑成功")
      console.log(row)
    },

    handleDeleteRow(row) {
      console.log(row);
    },
    handleDelete() {},
    handleDialogClosed() {},
  },
  handleAvatarSuccess(res, file) {
    this.imageUrl = URL.createObjectURL(file.raw);
  },
  handleSubmmit(){

  },
  beforeAvatarUpload(file) {
    const isJPG = file.type === "image/jpeg";
    const isLt2M = file.size / 1024 / 1024 < 2;

    if (!isJPG) {
      this.$message.error("Avatar picture must be JPG format!");
    }
    if (!isLt2M) {
      this.$message.error("Avatar picture size can not exceed 2MB!");
    }
    return isJPG && isLt2M;
  },
  //  setup() {
  //   const state = reactive({
  //     value1: '',
  //     value2: '',
  //     defaultTime1: [new Date(2000, 1, 1, 12, 0, 0)], // '12:00:00'
  //     defaultTime2: [
  //       new Date(2000, 1, 1, 12, 0, 0),
  //       new Date(2000, 2, 1, 8, 0, 0),
  //     ], // '12:00:00', '08:00:00'
  //   })

  //   return toRefs(state);
  // },
};
</script>

<style lang="less">
.avatar-uploader .el-upload {
  border: 1px dashed #d9d9d9;
  border-radius: 6px;
  cursor: pointer;
  position: relative;
  overflow: hidden;
}
.avatar-uploader .el-upload:hover {
  border-color: #409eff;
}
.avatar-uploader-icon {
  font-size: 28px;
  color: #8c939d;
  width: 100px;
  height: 100px;
  line-height: 100px;
  text-align: center;
}
.avatar {
  width: 100px;
  height: 100px;
  display: block;
}
</style>
