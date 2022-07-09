import { createStore } from 'vuex'

import app from './modules/app'
import iframe from './modules/iframe'
import menu from './modules/menu'
import tab from './modules/tab'
import user from './modules/user'
import org from './modules/org'

export default createStore({
  state: {
  },
  mutations: {
  },
  actions: {
  },
  modules: {
    app: app,
    iframe: iframe,
    menu: menu,
    tab: tab,
    user: user,
    org: org
  }
})
