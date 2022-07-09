<template>
  <div class="headerbar" :class="$store.state.app.collapse?'position-collapse-left':'position-left'">
    <!-- 导航收缩 -->
    <!-- <span class="hamburg">
      <el-menu class="el-menu-demo" :background-color="themeColor" text-color="#fff" :active-text-color="themeColor" mode="horizontal">
        <el-menu-item index="1" @click="onCollapse"><hamburger :isActive="collapse"></hamburger></el-menu-item>
      </el-menu>
    </span> -->

    <!-- 导航菜单 -->
    <span class="navbar">
      <el-menu :default-active="activeIndex" class="el-menu-demo"
        mode="horizontal" @select="handleSelectNavBar()">
        <el-menu-item index="1" @click="$router.push('/')">
          <i class="fa fa-home fa-lg"></i>
        </el-menu-item>
      </el-menu>
    </span>

    <!-- 工具栏 -->
    <span class="toolbar">
      <el-menu class="el-menu-demo" mode="horizontal">
        <!-- <el-menu-item index="1">
          <theme-picker class="theme-picker" :default="themeColor" @onThemeChange="handleThemeChange"></theme-picker>
        </el-menu-item> -->
        <el-menu-item index="2" v-popover:popover-lang>
          <li style="color:#fff;" class="fa fa-language fa-lg"></li>
          <el-popover ref="popover-lang" placement="bottom-start" trigger="click"
            v-model="langVisible">
            <div class="lang-item" @click="changeLanguage('zh_cn')">简体中文</div>
            <div class="lang-item" @click="changeLanguage('en_us')">English</div>
          </el-popover>
        </el-menu-item>
        <el-menu-item index="3" v-popover:popover-message>
          <el-badge :value="5" :max="99" class="badge" type="success">
            <li style="color:#fff;" class="fa fa-envelope-o fa-lg"></li>
          </el-badge>
          <el-popover ref="popover-message" placement="bottom-end" trigger="click">
            <message-panel></message-panel>
          </el-popover>
        </el-menu-item>
        <el-menu-item index="4" v-popover:popover-notice>
          <el-badge :value="4" :max="99" class="badge" type="success">
            <li style="color:#fff;" class="fa fa-bell-o fa-lg"></li>
          </el-badge>
          <el-popover ref="popover-notice" placement="bottom-end" trigger="click">
            <notice-panel></notice-panel>
          </el-popover>
        </el-menu-item>
        <el-menu-item index="5" v-popover:popover-personal>
          <span class="user-info"><img :src="user.avatar"/>{{user.name}}</span>
          <el-popover ref="popover-personal" placement="bottom-end" 
            trigger="click" :show-arrow="false">
            <personal-panel :user="user"></personal-panel>
          </el-popover>
        </el-menu-item>
      </el-menu>
    </span>
  </div>
</template>

<script>
import { mapState } from 'vuex'
// import Hamburger from '@/components/Hamburger'
// import ThemePicker from '@/components/ThemePicker'
// import LanguageSelector from '@/components/LanguageSelector'
// import Action from '@components/Toolbar/Action'
import NoticePanel from '@/views/NoticePanel'
import MessagePanel from '@/views/MessagePanel'
import PersonalPanel from '@/views/PersonalPanel'

export default {
  components: {
    // Hamburger,
    // ThemePicker,
    // LanguageSelector,
    // Action,
    NoticePanel,
    MessagePanel,
    PersonalPanel
  },
  data() {
    return {
      user: {
        name: 'King',
        avatar: '',
        role: '超级管理员',
        registerInfo: "注册时间:2021-09-12"
      },
      activeIndex: '1',
      langVisible: false
    }
  },
  methods: {
    openWindow(url) {
      window.open(url)
    },
    handleOnCollapse: function() {
      this.$store.commit('onCollapse')
    },
    handleThemeChange: function(themeColor) {
      this.$store.commit('setThemeColor', themeColor)
    },
    changeLanguage(lang) {
      lang === '' ? 'zh_cn' : lang
      this.$i18n.locale = lang
      this.langVisible = false
    },
    handleSelectNavBar(key, keyPath) {
      console.log(key, keyPath)
    },
  },
  mounted() {
    this.sysName = "King Platform"
    let user = sessionStorage.getItem('user')
    if (user) {
      this.user.name = user
      this.user.avatar = require('@/assets/user.png')
    }
  },
  computed: {
    ...mapState({
      themeColor: state => state.app.themeColor,
      collapse: state => state.app.collapse
    })
  }
}
</script>

<style scoped lang="less">
.headbar {
  position: fixed;
  top: 0;
  right: 0;
  z-index: 1030;
  height: 60px;
  line-height: 60px;
  border-color: rgba(180, 190, 190, 0.8);
  border-left-width: 1px;
  border-left-style: solid;
}
.hamburg, .navbar {
  float: left;
}
.toolbar {
  float: right;
}
.lang-item {
  font-size: 16px;
  padding-left: 8px;
  padding-top: 8px;
  padding-bottom: 8px;
  cursor: pointer;
}
.lang-item:hover {
  font-size: 18px;
  background: #b0d6ce4d;
}
.user-info {
  font-size: 20px;
  color: #fff;
  cursor: pointer;
  img {
    width: 40px;
    height: 40px;
    border-radius: 10px;
    margin: 10px 0px 10px 10px;
    float: right;
  }
}
.badge {
  line-height: 18px;
}
.position-left {
  left: 200px;
}
.position-collapse-left {
  left: 65px;
}
</style>