<script setup lang="ts">
import { onMounted, watch, ref } from 'vue'
import { useRoute } from 'vue-router'
import { useProject } from '../stores/project'
import Sidebar from '../components/Sidebar.vue'
import Topbar from '../components/Topbar.vue'

const route = useRoute()
const project = useProject()

// States
const sidebarOpen = ref(false)
const showLogin = ref(false)

function toggleLogin() {
  showLogin.value = !showLogin.value
}

onMounted(() => {
  if (project.projects.length === 0) {
    project.loadAll()
  }
  const id = String(route.params.projectId || '')
  if (id) {
    project.setCurrentById(id)
  }
})

watch(
  () => route.params.projectId,
  (id) => {
    if (typeof id === 'string' && id) {
      project.setCurrentById(id)
    }
  }
)

watch(
  () => route.fullPath,
  () => {
    showLogin.value = false
  }
)
</script>

<template>
  <div class="min-h-screen bg-bg text-fg flex flex-col max-w-screen">
    <!-- Topbar -->
    <Topbar
      @logo-click="sidebarOpen = !sidebarOpen"
      @toggle-login="toggleLogin"
    />

    <div class="flex flex-row min-h-0">
      <!-- Sidebar desktop -->
      <Sidebar
        class="hidden sm:block"
        :style="{
          width: 'var(--sidebar-width)',
          minHeight: 'calc(100vh - 3rem)',
          marginTop: '3rem' /* offset below topbar */
        }"
      />

      <!-- Sidebar mobile overlay -->
      <transition name="fade">
        <div
          v-if="sidebarOpen"
          class="fixed inset-0 z-40 bg-black/40 sm:hidden"
          @click="sidebarOpen = false"
        >
          <Sidebar
            mobile
            @click.stop
            style="width: 220px; min-height: 100vh; margin-top: 3rem"
          />
        </div>
      </transition>

      <!-- Main content -->
      <main
        class="flex-1 flex flex-col justify-between h-full pt-12 sm:pt-12 sm:ml-[var(--sidebar-width)]"
      >
        <router-view :show-login="showLogin" />
        <footer class="w-full text-center text-xs text-gray-400 mt-6">
          © 2025 GitDin — All rights reserved.
        </footer>
      </main>
    </div>
  </div>
</template>

<style scoped>

</style>
