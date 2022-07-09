<template>
  <el-scrollbar height="100%">
    <p v-for="item in 20" :key="item" class="scrollbar-demo-item"></p>
    <el-container class="container">
      <el-header height="30">
        <div style="float: right">
          <el-row>
            <el-col :span="24"
              ><div class="grid-content bg-purple-dark"></div
            ></el-col>
            <el-dropdown>
              <el-affix position="right" :offset="120">
                <el-button type="primary"
                  >请选择<i class="el-icon-arrow-down el-icon--right"></i>
                </el-button>
              </el-affix>
              <template #dropdown>
                <el-dropdown-menu>
                  <el-dropdown-item>已拒绝</el-dropdown-item>
                  <el-dropdown-item>已通过</el-dropdown-item>
                  <el-dropdown-item>未审核</el-dropdown-item>
                </el-dropdown-menu>
              </template>
            </el-dropdown>
          </el-row>
        </div>
      </el-header>

      <el-main>
        <el-table
          :data="eventData"
          border
          style="width: 100%"
          :cell-style="{ padding: '0' }"
          :header-cell-style="{
            color: '#fff',
            background: '#409EFF',
            height: '40px',
            padding: '0',
          }"
        >
          <el-table-column prop="matchType" label="赛事类别" />
          <el-table-column prop="matchName" label="赛事名称" />
          <el-table-column prop="startTime" label="报名时间" />
          <el-table-column prop="matchStartTime" label="比赛时间" />
          <el-table-column prop="ifApply" label="申请状态" />
          <el-table-column label="操作">
            <el-popover placement="top" :width="160" v-model:visible="visible">
              <p><i class="el-icon-warning"></i>确定通过审核</p>
              <div style="text-align: right; margin: 0">
                <el-button>取消</el-button>
                <el-button type="primary" color="#409EFF">确定</el-button>
              </div>
              <template #reference>
                <el-button @click="visible = true">恢复通过</el-button>
              </template>
            </el-popover>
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
</template>

<script>
import http from "@/api/http";

export default {
  components: {},
  data() {
    return {
      eventData: [],
      dialogVisible: true,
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
  }
};
</script>
.fl{
  float: right;
  margin-right:20px;
}
.fy{
  text-align:center;
  margin-top:30px;
}
.title{
  height:100%;
}
<style lang="less">
</style>