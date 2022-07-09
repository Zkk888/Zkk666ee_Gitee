export default {
  state: {
    orgTree:[],
    orgTreeLoaded: false
  },
  mutations: {
    setOrgTree(state, orgTree) {
      state.orgTree = orgTree
    },
    orgTreeLoaded(state, orgTreeLoaded) {
      state.orgTreeLoaded = orgTreeLoaded
    }
  }
}