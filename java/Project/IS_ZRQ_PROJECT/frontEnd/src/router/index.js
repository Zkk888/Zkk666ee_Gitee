import { createRouter, createWebHistory } from 'vue-router'
import Cookies from 'js-cookie'
// import Home from '../views/Home.vue'
import store from '@/store'
import { getIFramePath, getIFrameUrl } from '@/utils/iframe'
import http from '@/api/http'

const routes = [
  {
    path: '/',
    name: 'Home',
    component: () => import('@/views/Home.vue'),
    children:[]
  },
  {
    path: '/login',
    name: "Login",
    component: () => import('@/views/Login.vue')
  }
  // {
  //   path: '*',
  //   name: '404',
  //   component: () => import('@/views/404.vue')
  // }
]

const router = createRouter({
  history: createWebHistory(process.env.BASE_URL),
  routes: routes
})

router.beforeEach((to, from, next) => {
  let token = Cookies.get('token') || 'sss'
  let userName = sessionStorage.getItem('user')
  if (to.path === '/login') {
    if (token) {
      // next({ path: '/' })
      next()
    } else {
      next()
    }
  } else {
    if (!token) {
      next( { path: '/login' })
    } else {
      loadMenuAndRoutes(userName, to)
      next();
    }
  }
})

async function loadMenuAndRoutes(userName, to){
  //处理IFrame嵌套页面
  handleIFrameUrl(to.path)
  if (store.state.app.menuRouteLoaded) {
    return
  }

  http.menu.loadMenuTree()
  .then(res => {
    let dynamicRoutes = addDynamicRoutes(res.data)
    handleStaticComponent(router, dynamicRoutes);
    
    router.options.routes[0].children.forEach(x =>{
      router.addRoute('Home', x)
    })

    store.commit('menuRouteLoaded', true)
    store.commit('setNavTree', res.data)
  }).then(() => {
    // http.user.findPermissions({ 'username': userName }).then(res => {
    //   store.commit('setPerms', res.data)
    // })
  }).catch(res => {
    console.log(res)
  })

  

  // router.addRoute({
  //   path: '/teaching/teacher-teaching',
  //   name: 'test',
  //   component: () => import('@/views/Teaching/Teacher-teaching.vue')
  // })
}

function handleStaticComponent(router, routes){
  // for (let i = 0; i < routes.length; i++){
  //   if()
  // }

  router.options.routes[0].children = router.options.routes[0].children.concat(routes)
}

function handleIFrameUrl(path) {
  // 嵌套页面，保存iframeUrl到store，供IFrame组件读取展示
  let url = path
  let length = store.state.iframe.iframeUrls.length
  for(let i=0; i<length; i++) {
    let iframe = store.state.iframe.iframeUrls[i]
    if(path != null && path.endsWith(iframe.path)) {
      url = iframe.url
      store.commit('setIFrameUrl', url)
      break
    }
  }
}

function addDynamicRoutes(menuList = [], routes = []) {
  let temp = []
  for (let i = 0; i < menuList.length; i++){
    if (menuList[i].children && menuList[i].children.length >= 1){
      temp = temp.concat(menuList[i].children)
    } else if (menuList[i].url && /\S/.test(menuList[i].url)) {
      menuList[i].url = menuList[i].url.replace(/^\//, '')

      var route = {
        path: menuList[i].url,
        component: null,
        name: menuList[i].name,
        meta: {
          icon: menuList[i].icon,
          index: menuList[i].id
        }
      }

      let path = getIFramePath(menuList[i].url)
      if (path) {
        console.log('ifram:' + path)
        // 如果是嵌套页面, 通过iframe展示
        route['path'] = path
        route['component'] = resolve => require([`@/views/IFrame`], resolve)
        // 存储嵌套页面路由路径和访问URL
        let url = getIFrameUrl(menuList[i].url)
        let iFrameUrl = {'path': path, 'url': url}
        store.commit('addIFrameUrl', iFrameUrl)
      } else {
        try {
          // 根据菜单URL动态加载vue组件，这里要求vue组件须按照url路径存储
          // 如url="sys/user"，则组件路径应是"@/views/sys/user.vue",否则组件加载不到
          let array = menuList[i].url.split('/')
          let url = ''
          for (let i = 0; i < array.length; i++){
            let words = array[i].split('-')
            let xx = ''
            for(let j = 0; j < words.length; j++){
              xx += words[j].substr(0,1).toUpperCase() + words[j].substr(1)
            }
            url += xx + '/'
          }

          url = url.substr(0, url.length - 1)
          route['component'] = ()=>import('@/views/' + url) //resolve => require([`@/views/${url}`], resolve)
        } catch (e) {
          console.log(e)
        }
      }

      routes.push(route)
    }
  }

  if (temp.length > 0){
    addDynamicRoutes(temp, routes)
  }

  return routes
}

export default router
