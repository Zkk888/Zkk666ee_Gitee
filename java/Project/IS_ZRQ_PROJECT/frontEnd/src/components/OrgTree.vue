<template>
  <el-tree show-checkbox node-key="id"
    :props="defaultProps" :data="orgs"
    :default-expanded-keys="expandKeys">
  </el-tree>
</template>

<script>
export default {
  name: 'OrgTree',
  data() {
    return {
      orgs: [],
      defaultProps: {
        children: 'children',
        label: 'name'
      },
      expandKeys: []
    }
  },
  props: {
    data: {
      type: Array,
      defaut: []
    },
    defaultExpandedKeys: {
      type: Array,
      defaut: []
    }
  },
  mounted() {
    this.orgs = this.data
    this.expandKeys = this.defaultExpandedKeys
  },
  watch: {
    data(val) {
      this.orgs = val
    },
    defaultExpandedKeys(val) {
      this.expandKeys = val
    }
  }
}
</script>