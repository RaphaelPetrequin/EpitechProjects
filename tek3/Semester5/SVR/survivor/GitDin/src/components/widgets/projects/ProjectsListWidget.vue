<script setup lang="ts">
import { ref, computed, onMounted } from 'vue'
import { useProject } from '../../../stores/project'
import { useRouter } from 'vue-router'
import { useAuth } from '../../../stores/auth.ts'

defineProps<{ widget?: any }>()

const auth = useAuth()
const store = useProject()
const search = ref('')
const statusFilter = ref('')
const router = useRouter()
const hovering = ref(false)

onMounted(() => {
  if (store.projects.length === 0) store.loadAll()
})

function getCorporateImg(i: number) {
  return new URL(`../../../assets/corporates/${(i % 15) + 1}.webp`, import.meta.url).href
}

const projects = computed(() => {
  const query = search.value.trim().toLowerCase()
  return store.projects.filter(p => {
    const matchesSearch = !query || p.name.toLowerCase().includes(query)

    let matchesFilter = true
    if (statusFilter.value === 'Seed') matchesFilter = p.project_status === 'Seed'
    if (statusFilter.value === 'Growth') matchesFilter = p.project_status === 'Growth'
    if (statusFilter.value === 'Early Stage') matchesFilter = p.project_status === 'Early Stage'
    if (statusFilter.value === 'Scale-up') matchesFilter = p.project_status === 'Scale-up'

    return matchesSearch && matchesFilter
  })
})

const currentId = computed(() => store.currentId)

function select(name: string) {
  const found = store.projects.find(p => p.name === name)
  if (found) {
    store.setCurrentById(String(found.id))
    router.push({
      name: 'category',
      params: { projectId: found.id, slug: 'projects' }
    })
  }
}

function onCreate() {
  router.push('/projects/create/new')
}

// Cycled gradients
const gradients = [
  'linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%)'
]

function pct(needed?: number, funded?: number) {
  const n = Number(needed ?? 0); const f = Number(funded ?? 0)
  if (n <= 0) return 0
  return Math.min(100, Math.round((f / n) * 100))
}
function fmt(n?: number) {
  return new Intl.NumberFormat('en-US').format(Number(n ?? 0))
}
</script>

<template>
  <div class="text-sm px-[30px] mt-2 max-w-3xl mx-auto w-full">
    <!-- 🔎 Search + Funding filter -->
    <div class="mb-6 flex gap-4">
      <input
        v-model="search"
        type="text"
        placeholder="🔍 Search"
        class="flex-1 p-3 border border-gray-300 shadow
              focus:outline-none focus:ring-1 focus:ring-black text-black bg-white"
      />

      <select
        v-model="statusFilter"
        class="p-3 border border-gray-300 shadow
              focus:outline-none focus:ring-1 focus:ring-black text-black bg-white"
      >
        <option value="">All</option>
        <option value="Seed">Seed</option>
        <option value="Growth">Growth</option>
        <option value="Early Stage">Early Stage</option>
        <option value="Scale-up">Scale-up</option>
      </select>
    </div>

    <!-- Bouton create visible uniquement pour admin -->
    <div v-if="auth.user?.role === 'admin'">
      <button
        type="button"
        class="px-4 py-2 text-white font-semibold rounded shadow transition"
        :style="{ backgroundColor: hovering ? '#C174F2' : '#D5A8F2' }"
        @mouseover="hovering = true"
        @mouseleave="hovering = false"
        @click="onCreate"
      >
        Create a new project
      </button>
    </div>

    <div class="grid grid-cols-1 gap-0">
      <template v-for="(p, i) in projects" :key="p.id">
        <button
          type="button"
          @click="select(p.name)"
          :style="{ background: gradients[i % gradients.length] }"
          :class="[
            'text-left p-3 transition hover:shadow-sm focus:outline-none focus:ring-2 focus:ring-accent rounded-none shadow-bl',
            currentId === p.id ? 'ring-2 ring-accent' : '',
            i !== 0 ? 'mt-12' : ''
          ]"
          :aria-pressed="currentId === p.id"
        >
        <div class="flex items-start justify-between gap-2 mb-2">
          <div class="font-semibold truncate">{{ p.name }}</div>
          <div v-if="p.needed_money > 0 || p.funded_money > 0" class="text-xs opacity-80 whitespace-nowrap font-bold">
            £{{ fmt(p.funded_money) }} / £{{ fmt(p.needed_money) }}
          </div>
        </div>
        <div class="flex items-start justify-between gap-2 mb-2">
          <p class="text-xs opacity-80 line-clamp-3 mb-2">
            {{ p.description }}
          </p>
          <span class="px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">
            {{ p.project_status }}
          </span>
        </div>
          <div
            v-if="p.needed_money > 0 || p.funded_money > 0"
            class="h-2 w-full bg-transparent border border-border overflow-hidden"
          >
            <div
              class="h-full bg-white"
              :style="{ width: pct(p.needed_money, p.funded_money) + '%' }"
            />
          </div>
        </button>
        <img
          :src="getCorporateImg(p.id)"
          alt=""
          class="w-full object-cover cursor-pointer shadow-bl"
          draggable="false"
          @click="select(p.name)"
        />
      </template>
    </div>

    <!-- No results -->
    <div v-if="projects.length === 0" class="mt-6 text-center text-gray-500">
      No projects found.
    </div>
  </div>
</template>
