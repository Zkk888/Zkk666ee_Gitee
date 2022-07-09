<template>
  <el-scrollbar height="400px">
  <el-container class="container">
    <el-header height="30">
      <div style="float:right">
        <el-button type="primary" icon="el-icon-add" size="small" @click="handleInsert()">发布</el-button>
        <el-button type="dange" icon="el-icon-delete" size="small" @click="handleDelete()">删除</el-button>
      </div>
    </el-header>
    <el-main>
      <el-table :data="trainData" :row-style="{height:'20px'}"
        :cell-style="{padding:'0'}"
        :header-cell-style="{color:'#fff',background:'#00bfbf',height:'20px', padding:'0'}">
          <el-table-column type="selection" width="120" align="center"/>

          <el-table-column prop="id" label="编号"/>
          <el-table-column prop="trainName" label="训练名称"/>
          <el-table-column prop="trainStartTime" label="训练时间"/>
          <el-table-column prop="trainAddress" label="训练地点"/>
          <el-table-column prop="trainTime" label="训练时长(分钟)"/>
          <el-table-column prop="manager" label="教练"/>
          <el-table-column prop="personnel" label="参与成员"/>

          <el-table-column label="操作">
            <template #default="scoped">     <!--scoped-->
              <el-button type="primary" size="small" @click="handleEditRow(scoped.row,scoped.$index)">编辑</el-button>
              <el-button type="danger" size="small" @click="handleDeleteRow(scoped.row)">删除</el-button>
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

  <el-dialog :data="trainForm" title="编辑训练计划" v-model="dialogVisible"
    width="500px" @close="handleDialogClosed">
    <el-form :model="trainForm" size="small" ref="trainForm" label-width="120">   <!--ref-->
      <el-form-item label="训练名称:">
        <!-- <el-input v-model="trainForm.trainName" autocomplete="off" clearable placeholder="请输入训练名称"/> -->
        <el-input  v-model="trainForm.trainName" autocomplete="off"/>          <!--  v-model是双向绑定 -->
      </el-form-item>

      <el-form-item label="开始时间:">
          <el-date-picker type="datetime" v-model="trainForm.trainStartTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>
      <el-form-item label="结束时间">
       <el-date-picker type="datetime" v-model="trainForm.trainEndTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>

      <el-form-item label="训练地点">
        <el-select v-model="trainForm.trainAddress" placeholder="请选择地点">
          <el-option v-for="item in trainData2"
            :key="item.trainAddress" :value="item.trainAddress"/>
        </el-select>
      </el-form-item>

      <el-form-item label="教练">
        <el-select v-model="trainForm.manager" placeholder="请选择教练">
          <el-option v-for="item in trainData2"
             :key="item.tranManager" :value="item.trainManager"/>
        </el-select>
      </el-form-item>
     
     <el-form-item label="参与人员">
        <el-select v-model="trainForm.personnel" placeholder="参与人员">
          <el-option v-for="item in trainData2"
            :key="item.trainPersonnel"  :value="item.trainPersonnel"/>
        </el-select>
      </el-form-item>

      <el-form-item style="width:80%">
               <el-button type="primary" style="width:40%"
               @click="handleSubmit1(trainForm)">修改</el-button>
                <el-button type="primary" style="width:40%"
               @click="handleSubmit2(trainForm)">重置</el-button>
      </el-form-item>
    </el-form>
  </el-dialog>


<!-- =================================================================================================================================== -->
<!-- =================================================================================================================================== -->


<el-dialog :data="trainInsert" title="发布训练计划" v-model="dialogVisible2"
    width="500px" @close="handleDialogClosed">
    <el-form :model="trainInsert" size="small" ref="trainInsert" label-width="120">   <!--ref-->
     <el-form-item label="ID">
        <el-input  v-model="trainInsert.id" autocomplete="off" placeholder="请输入ID"/>
      </el-form-item>
      <el-form-item label="训练名称:">
        <el-input  v-model="trainInsert.trainName" autocomplete="off" placeholder="请输入训练名称"/>          <!--  v-model是双向绑定 -->
      </el-form-item>
      <el-form-item label="开始时间:">
          <el-date-picker type="datetime" v-model="trainInsert.trainStartTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>
      <el-form-item label="结束时间">
          <el-date-picker type="datetime" v-model="trainInsert.trainEndTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>
     <el-form-item label="训练地点">
        <el-select v-model="trainInsert.trainAddress" placeholder="请选择地点">
          <el-option v-for="item in trainData2"
            :key="item.trainAddress" :value="item.trainAddress"/>
        </el-select>
      </el-form-item>

      <el-form-item label="教练">
        <el-select v-model="trainInsert.manager" placeholder="请选择教练">
          <el-option v-for="item in trainData2"
             :key="item.trainManager" :value="item.trainManager"/>
        </el-select>
      </el-form-item>
     
     <el-form-item label="参与人员">
        <el-select v-model="trainInsert.personnel" placeholder="参与人员">
          <el-option v-for="item in trainData2"
            :key="item.trainPersonnel"  :value="item.trainPersonnel"/>
        </el-select>
      </el-form-item>
      <!-- <el-form-item label="俱乐部ID">
        <el-input  v-model="trainInsert.clubId" autocomplete="off" placeholder="请输入俱乐部ID"/>
      </el-form-item>
      <el-form-item label="俱乐部团队ID">
        <el-input  v-model="trainInsert.clubTeamId" autocomplete="off" placeholder="请输入俱乐部团队ID"/>
      </el-form-item>
      <el-form-item label="训练类别">
        <el-input  v-model="trainInsert.trainClassify" autocomplete="off" placeholder="请输入训练类别"/>
      </el-form-item>
      <el-form-item label="训练时长">
        <el-input  v-model="trainInsert.trainTime" autocomplete="off" placeholder="请输入训练时长"/>
      </el-form-item>
      <el-form-item label="创造者">
        <el-input  v-model="trainInsert.creater" autocomplete="off" placeholder="请输入创造者"/>
      </el-form-item> -->
      <!-- <el-form-item label="创造时间">
        <el-date-picker type="datetime" v-model="trainInsert.createTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>
      <el-form-item label="更新时间">
        <el-date-picker type="datetime" v-model="trainInsert.updateTime" placeholder="选择日期">
            </el-date-picker>
      </el-form-item>
      <el-form-item label="教练ID">
        <el-input  v-model="trainInsert.managerId" autocomplete="off" placeholder="请输入教练ID"/>
      </el-form-item>
      <el-form-item label="参与人员ID">
        <el-input  v-model="trainInsert.personnelId" autocomplete="off" placeholder="请输入参与人员ID"/>
      </el-form-item> -->
     

      <el-form-item style="width:80%">
               <el-button type="primary" style="width:40%"
               @click="handleSubmit3(trainInsert)">发布</el-button>
                <el-button type="primary" style="width:40%"
               @click="handleSubmit2(trainInsert)">重置</el-button>
      </el-form-item>
    </el-form>
  </el-dialog>
  </el-scrollbar>
</template>

<script>
import http from '@/api/http'
//import Editor from '@/components/Editor.vue';

export default {
 // components: { Editor },
  data(){
    return{
      trainData:[],  //vue 对象数据放到视图  大
      trainData2:[],
      trainForm:{},  //双向交互   scoped    小
      tableData: [],
      trainInsert:{},//插入的值
      dialogVisible: false,
      dialogVisible2: false,
      pageSize:10,
      pageNum:1,
      total:1000,
      istag: true,
    }
  },
  mounted(){
    this.loadData();
  },
  methods:{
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
    async loadData(){
      let _this = this;
      let res = await http.train.selects({pageNum: _this.pageNum, pageSize: _this.pageSize});
      let ress = await http.train.selectAll();
      _this.trainData2 = ress.data
      _this.trainData = res.data.list  //加载到trainData中
      _this.total = res.data.total;
      console.log(_this.trainData)
      console.log(_this.trainData2)
 
    },
     handleEditRow(row, index){
      let __this=this
     //  console.log(row)
     // console.log(index)
      this.dialogVisible = true
      __this.trainForm=__this.trainData[index]  //获取该行数据的索引
    },
    handleDeleteRow(row){
      http.train.del(row),
     alert("删除成功"),
      console.log(row)
    },
    handleInsert(){
      this.dialogVisible2 = true
    },
    handleDelete(){
    },
    handleSubmit1(row){
      this.dialogVisible = false,
      http.train.update(row),
      alert("编辑成功")
      console.log(row)
        },
      
    handleSubmit2(row){
      alert("重置成功")
      
      console.log(row)
      },
    
    handleSubmit3(row){
    this.dialogVisible2 = false,
    http.train.insert(row),
      alert("发布成功")
      console.log(row)
      },
    
  
  }
}
</script>


<style lang="less">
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
</style>