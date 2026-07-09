import './assets/main.css'

import { createApp } from 'vue'
import { createPinia } from 'pinia'
import App from './App.vue'
import router from './router'
import { useAuth } from './stores/auth'

createApp(App).use(createPinia()).use(router).mount('#app')
const auth = useAuth();
auth.loadFromStorage();
