<script setup lang="ts">
import { onMounted, ref, computed } from 'vue'
import { ChevronLeft, ChevronRight } from 'lucide-vue-next'
import { useProject } from '../../../stores/project'
import type { Project } from '../../../stores/project'

defineProps<{ widget?: any }>()

const project = useProject()
let scaling_projects = ref<Project[]>([])
let current_index = ref(0)
const currentProject = computed(() => scaling_projects.value[current_index.value])

onMounted(() => {
  if (project.projects.length === 0) {
    project.loadAll().then(() => {
      if (project.projects.length > 0) {
        project.setCurrentById(String(project.projects[0].id))
        scaling_projects.value = project.projects.filter(p => p.project_status === 'Scale-up')
      }
    })
  } else {
    project.setCurrentById(String(project.projects[0].id))
    scaling_projects.value = project.projects.filter(p => p.project_status === 'Scale-up')
  }
})

function prev() {
  if (scaling_projects.value.length === 0) return
  current_index.value = (current_index.value - 1 + scaling_projects.value.length) % scaling_projects.value.length
}

function next() {
  if (scaling_projects.value.length === 0) return
  current_index.value = (current_index.value + 1) % scaling_projects.value.length
}

// Gestion du swipe mobile
let startX = 0
let endX = 0

function handleTouchStart(e: TouchEvent) {
  startX = e.touches[0].clientX
}

function handleTouchEnd(e: TouchEvent) {
  endX = e.changedTouches[0].clientX
  const delta = endX - startX
  if (Math.abs(delta) > 40) {
    if (delta < 0) next()
    else prev()
  }
}
</script>

<template>
  <div class="max-w-3xl mx-auto w-full">
    <h2 class="text-xl font-bold flex items-center gap-2 text-jeb">
      Some projects in Scale-up phase
    </h2>
  </div>
  <div
    class="relative shadow-bl rounded-none p-8 w-full mx-auto flex flex-col items-center max-w-3xl"
    style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%);"
    @touchstart="handleTouchStart"
    @touchend="handleTouchEnd"
  >
    <!-- Flèches desktop uniquement -->
    <div class="absolute left-8 top-1/2 -translate-y-1/2 z-10 hidden sm:block">
      <button
        @click="prev"
        class="p-2 rounded-full bg-white border-2 border-white flex items-center justify-center transition
               hover:bg-[#fae0ab] active:bg-[#e6c97a]"
      >
        <ChevronLeft class="w-6 h-6" style="color: #754f8d;" />
      </button>
    </div>
    <div class="absolute right-8 top-1/2 -translate-y-1/2 z-10 hidden sm:block">
      <button
        @click="next"
        class="p-2 rounded-full bg-white border-2 border-white flex items-center justify-center transition
               hover:bg-[#fae0ab] active:bg-[#e6c97a]"
      >
        <ChevronRight class="w-6 h-6" style="color: #754f8d;" />
      </button>
    </div>
    <div class="w-full flex flex-col items-center sm:px-0 xl:px-16 lg:px-16 md:px-16">
      <div class="text-lg font-semibold mb-2 text-center break-words">{{ currentProject?.name }}</div>
      <div class="text-xs opacity-70 mb-2 text-center break-words">
        £{{ currentProject?.funded_money }} / £{{ currentProject?.needed_money }}
      </div>
      <p class="text-sm opacity-80 mb-4 text-center break-words">{{ currentProject?.description }}</p>
    </div>
  </div>
</template>