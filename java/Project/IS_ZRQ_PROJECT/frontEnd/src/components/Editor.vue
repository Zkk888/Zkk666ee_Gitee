<template>
  <quill-editor class="editor"
    v-model="content"
    ref="myQuillEditor"
    :options="editorOption"
    @blur="onEditorBlur($event)"
    @focus="onEditorFocus($event)"
    @change="onEditorChange($event)">
  </quill-editor>
</template>

<script>
export default {
  name: "Editor",
  data() {
    return {
      content: null,
      editorOption: {}
    }
  },
  methods: {
    onEditorBlur(){

    },
    onEditorFocus(){

    },
    onEditorChange(){

    }
  }
}
</script>