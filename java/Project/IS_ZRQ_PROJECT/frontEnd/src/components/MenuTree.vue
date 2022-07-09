<template>
  <el-sub-menu v-if="menu.children && menu.children.length >= 1" :index="'' + menu.id">
    <template v-slot:title >
      <i :class="menu.menuIcon"></i>
      <span>{{menu.name}}</span>
    </template>
    <MenuTree v-for="item in menu.children" :key="item.id" :menu="item"></MenuTree>
  </el-sub-menu>
  <el-menu-item v-else :index="'' + menu.id" @click="handleRoute(menu)" style="height:40px;inline-height:40px;font-size:12px">
    <i :class="menu.menuIcon"></i>
    <span>{{menu.name}}</span>
  </el-menu-item>
</template>

<script>
import { getIFramePath } from '@/utils/iframe'

export default {
  name: 'MenuTree',
  props:{
    menu: {
      type: Object,
      required: true
    }
  },
  methods:{
    handleRoute(menu){
      let path = getIFramePath(menu.url)
      if(!path){
        path = menu.url
      }
      // console.log('handleRoute:' + path)
      // console.log(this.$router.options.routes);
      this.$router.push("/" + path)
    }
  }
}
</script>
