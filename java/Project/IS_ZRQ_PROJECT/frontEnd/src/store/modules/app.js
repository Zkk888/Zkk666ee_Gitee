export default {
  state: {
    appName: '爱体育管理平台',
    themeColor: '#14889A',
    oldThemeColor: '#14889A',
    collapse: false,
    menuRouteLoaded: false
  },
  getters: {
    collapse(state) {
      return state.collapse
    }
  },
  mutations: {
    onCollapse(state) {
      state.collapse = !state.collapse
    },
    setThemeColor(state, themeColor) {
      state.oldThemeColor = state.themeColor;
      state.themeColor = themeColor;
    },
    menuRouteLoaded(state, menuRouteLoaded) {
      state.menuRouteLoaded = menuRouteLoaded
    }
  },
  actions: {

  }
}