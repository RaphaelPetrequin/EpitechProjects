<script setup lang="ts">
import { ref, computed } from 'vue'
import { useAuth } from '../stores/auth'
import UserPopup from './widgets/login/UserWidget.vue'
import AdminDashboard from './widgets/admin/DashboardKpiWidget.vue'
import AdminUserManagement from './widgets/admin/UserManagementWidget.vue'
import AdminUserDetail from './widgets/admin/UserDetailWidget.vue'

const faviconUrl = computed(() => import.meta.env.BASE_URL + 'favicon.ico')
const loggedIcon = '/logged.webp'
const notLoggedIcon = '/not_logged.webp'

const auth = useAuth()
auth.loadFromStorage()

const emit = defineEmits<{
  (e: 'logo-click'): void
  (e: 'toggle-login'): void
}>()

function handleLoginClick() {
  emit('toggle-login')
}

// Popup state
const showUserMenu = ref(false)
function toggleUserMenu() {
  showUserMenu.value = !showUserMenu.value
}
function closeUserMenu() {
  showUserMenu.value = false
}

// Admin dashboard state
const showAdminWidget = ref(false)
function openDashboard() {
  showAdminWidget.value = true
  closeUserMenu()
}
</script>

<template>
  <header class="fixed top-0 left-0 flex flex-row w-full h-12 items-center justify-between px-6 bg-topbar border-b border-border [box-shadow:0_8px_1000px_-2px_rgba(0,0,0,0.5)] z-50">
    <div class="flex items-center gap-2">
      <img :src="faviconUrl" alt="Logo" class="w-6 h-6 cursor-pointer" @click="emit('logo-click')" />
      <span class="text-xl font-bold text-fg">JEB Incubator</span>
    </div>

    <div class="relative">
      <template v-if="!auth.isLoggedIn">
        <button class="flex items-center gap-2 text-xs text-fg" @click="handleLoginClick">
          <img :src="notLoggedIcon" alt="Login" class="w-6 h-6" />
        </button>
      </template>

      <template v-else>
        <button @click="toggleUserMenu" class="flex items-center gap-2">
          <img :src="loggedIcon" alt="User" class="w-6 h-6" />
        </button>

        <UserPopup
          :show="showUserMenu"
          :onClose="closeUserMenu"
          @show-dashboard="openDashboard"
        />
      </template>
    </div>
  </header>

  <!-- Admin dashboard displayed on screen, outside popup -->
  <AdminDashboard v-if="showAdminWidget" />
  <AdminUserManagement v-if="showAdminWidget" />
  <AdminUserDetail v-if="showAdminWidget" />
</template>
