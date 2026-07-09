<script setup lang="ts">
import { ref } from 'vue'
import { useAuth } from '../../../stores/auth.ts'
import { useRoute, useRouter } from 'vue-router'

const auth = useAuth()
const route = useRoute()

const props = defineProps<{
  label?: string
  color?: string
  hoverColor?: string
}>()

const router = useRouter()
const hovering = ref(false)

function handleUpdate() {
  const projectId = Number(route.params.projectId)
  router.push(`/projects/${projectId}/update`)
}
</script>

<template>
    <button v-if="auth.user?.role === 'admin' || (auth.user?.role === 'founder' && Number(auth.user.startup_id) === Number(route.params.projectId))"
      type="button"
      class="px-4 py-2 text-white font-semibold rounded shadow transition max-w-3xl mx-auto w-full"
      :style="{
        backgroundColor: hovering ? (props.hoverColor ?? '#C174F2') : (props.color ?? '#D5A8F2')
      }"
      @mouseover="hovering = true"
      @mouseleave="hovering = false"
      @mousedown="hovering = true"
      @mouseup="hovering = false"
      @click="handleUpdate"
    >
      {{ props.label ?? 'Update' }}
    </button>
</template>
