<script setup lang="ts">
import { ref, onMounted, onBeforeUnmount, computed } from 'vue'
import { useRouter } from 'vue-router'
import { useAuth } from '../../../stores/auth.ts'
import { useCategories } from '../../../stores/categories.ts'

const props = defineProps<{
  show: boolean
  onClose: () => void
}>()

const auth = useAuth()
auth.loadFromStorage()

const router = useRouter()
const popupRef = ref<HTMLElement | null>(null)
const categories = useCategories()

// Close popup if clicked outside
function handleClickOutside(event: MouseEvent) {
  if (popupRef.value && !popupRef.value.contains(event.target as Node)) {
    props.onClose()
  }
}

onMounted(() => {
  document.addEventListener('mousedown', handleClickOutside)
})

onBeforeUnmount(() => {
  document.removeEventListener('mousedown', handleClickOutside)
})

function handleLogout() {
  auth.logout()
  props.onClose()
  window.location.href = '/'
}

function openCategory(slug: string) {
  props.onClose()
  router.push({ name: 'category', params: { slug } })
}

// Compute widgets to show based on role
const roleWidgets = computed(() => {
  if (!auth.isLoggedIn) return []
  if (auth.user?.role === 'admin') {
    return categories.admin
  }
  if (auth.user?.role === 'founder') {
    return categories.founder
  }
  return []
})
</script>

<template>
  <transition name="slide-fade">
    <div
      v-if="props.show"
      ref="popupRef"
      class="absolute right-0 mt-2 w-56 bg-white border border-gray-300 rounded shadow-lg z-50"
    >
      <!-- User info -->
      <div class="p-4 text-sm text-gray-800">
        <div class="font-semibold">{{ auth.user?.name }} ({{ auth.user?.role }})</div>
        <div class="text-xs opacity-70">{{ auth.user?.email }}</div>
      </div>
      <hr />

      <!-- Role-based widgets -->
      <div v-for="cat in roleWidgets" :key="cat.slug">
        <button
          class="w-full text-left px-4 py-2 text-black hover:bg-gray-200 rounded"
          @click="openCategory(cat.slug)"
        >
          {{ cat.name }}
        </button>
      </div>

      <!-- Logout -->
      <button
        @click="handleLogout"
        class="w-full text-left px-4 py-2 text-red-500 hover:bg-gray-100"
      >
        Logout
      </button>
    </div>
  </transition>
</template>

<style scoped>
.slide-fade-enter-active,
.slide-fade-leave-active {
  transition: all 0.2s ease;
}
.slide-fade-enter-from,
.slide-fade-leave-to {
  opacity: 0;
  transform: translateX(10px);
}
</style>
