<template>
  <div class="iframe-container">
    <iframe :src="src" scrolling="auto" frameborder="0" 
      class="frame" :onload="onLoaded()">
    </iframe>
  </div>
</template>

<script>

export default {
  data(){
    return {
      src: "",
      loading: null
    };
  },
  methods: {
    resetUrl(url) {
      this.src = url;
      this.load();
    },
    load(){
      this.loading = this.$loading({
        lock: true,
        text: "加载中...",
        spinner: 'el-icon-loading',
        background: 'rgba(0, 0, 0, 0.5)',
        target: document.querySelector("#main-container")
      })
    },
    onLoaded(){
      if(this.loading){
        this.loading.close()
      }
    }
  },
  mounted(){
    this.resetUrl(this.$store.state.iframe.iframeUrl);
  },
  watch: {
    $route:{
      handler(){
        this.resetUrl(this.$store.state.iframe.iframeUrl)
      }
    }
  }
};
</script>

<style lang="less">

.iframe-container {
  position: absolute;
  top: 0px;
  left: 0px;
  right: 0px;
  bottom: 0px;
  .frame {
    width: 100%;
    height: 100%;
  }
}
</style>