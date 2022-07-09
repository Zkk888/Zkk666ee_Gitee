export default {
  state: {
    mainTabs: [],
    mainTabsActiveName: ''
  },
  mutations: {
    updateMainTabs(state, tabs) {
      state.mainTabs = tabs
    },
    updateMainTabsActiveName(state, activeName) {
      state.mainTabsActiveName = activeName
    }
  }
}