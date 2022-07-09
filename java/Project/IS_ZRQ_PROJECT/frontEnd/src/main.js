import { createApp } from 'vue'
import App from './App.vue'
import router from './router'
import store from './store'
import ElementPlus from 'element-plus'
import { QuillEditor } from 'vue-quill-editor'
import 'element-plus/dist/index.css'
import 'quill/dist/quill.core.css'
import 'quill/dist/quill.snow.css'
import 'quill/dist/quill.bubble.css'

const app = createApp(App)
app.use(store)
app.use(router)
app.use(ElementPlus)
app.use(QuillEditor)
app.mount('#app')
