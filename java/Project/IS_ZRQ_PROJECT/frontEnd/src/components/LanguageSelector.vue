<template>
  <div class="lang-selector" :style="istyle" v-popover:popover>
    <li :style="iconStyle" :class="icon"></li>
    <el-popover ref="popover" placement="bottom-start" 
      :trigger="trigger" v-model="visible">
      <div class="item" @click="changeLanguage('zh_cn')">简体中文</div>
      <div class="item" @click="changeLanguage('en_us')">English</div>
    </el-popover>
  </div>
</template>

<script>
export default {
  name: 'LanguageSelector',
  props: {
    istyle: {
      type: String,
      default: 'width:60px;'
    },
    icon: {
      type: String,
      default: 'fa fa-language fa-lg'
    },
    iconStyle: {
      type: String,
      default: 'color:#fff;'
    },
    trigger: {
      type: String,
      default: 'click'
    }
  },
  data() {
    return {
      visible: false
    }
  },
  methods: {
    changeLanguage(lang) {
      lang ==='' ? 'zh_cn' : lang
      this.$i18n.local = lang
      this.visible = false
    }
  }
}
</script>

<style lang="less" scoped>
.item {
  font-size: 16px;
  padding-left: 5px;
  padding-top: 5px;
  padding-bottom: 5px;
  cursor: pointer;
}
.language-selector:hover {
  background: #636b6931;
}
.item:hover {
  font-size: 18px;
  background: #b0d6ce4d;
}
</style>