<script setup lang="ts">
import { ref } from 'vue'
import api from '../../../api/apiService'
import { useAuth } from '../../../stores/auth'
import { useRoute, useRouter } from 'vue-router'

const { label, color, hoverColor } = defineProps<{
  label?: string
  color?: string
  hoverColor?: string
}>()

const route = useRoute()
const router = useRouter()
const hovering = ref(false)
const auth = useAuth()


async function handleDelete() {
  if (!confirm('Do you really want to delete this project ?')) return

  try {
    const projectId = Number(route.params.projectId)
    await api.deleteProject(projectId)
    alert('Projet Deleted')
    router.push('/')
  } catch (err: any) {
    console.error(err)
    alert(err?.message ?? 'Cannot delete the project')
  }
}
</script>

<template>
  <button v-if="auth.user?.role === 'admin' || (auth.user?.role === 'founder' && Number(auth.user.startup_id) === Number(route.params.projectId))"
    type="button"
    class="px-4 py-2 text-white font-semibold rounded shadow transition max-w-3xl mx-auto w-full"
    :style="{
      backgroundColor: hovering ? (hoverColor ?? '#F18585') : (color ?? '#F49C9C')
    }"
    @mouseover="hovering = true"
    @mouseleave="hovering = false"
    @mousedown="hovering = true"
    @mouseup="hovering = false"
    @click="handleDelete"
  >
    {{ label ?? 'Delete' }}
  </button>
</template>
