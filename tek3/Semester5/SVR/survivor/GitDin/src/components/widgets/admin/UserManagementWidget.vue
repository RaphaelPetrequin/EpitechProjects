<script setup lang="ts">
import { ref, onMounted, computed } from 'vue'
import apiService from '../../../api/apiService'
import { useUserStore } from '../../../stores/user.ts'

const userStore = useUserStore()

const emit = defineEmits<{
  (e: 'open', slug: string): void
}>()

type User = {
  id: number
  name: string
  email: string
  role: string
  founder_id: number | null
  investor_id: number | null
}

const users = ref<User[]>([])
const loading = ref(false)
const error = ref<string | null>(null)
const search = ref('')

async function fetchUsers() {
  loading.value = true
  error.value = null
  try {
    const res = await apiService.getUsers()
    if (res.status !== 200) throw new Error('Failed to fetch users')
    users.value = res.data.users
  } catch (err: any) {
    console.error(err)
    error.value = 'Could not load users'
  } finally {
    loading.value = false
  }
}

onMounted(fetchUsers)

const gradients = [
  'linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%)',
]

const filteredUsers = computed(() => {
  const q = search.value.trim().toLowerCase()
  if (!q) return users.value
  return users.value.filter(u => u.name.toLowerCase().includes(q) || u.role.toLowerCase().includes(q))
})
</script>

<template>
  <div class="p-6 max-w-4xl mx-auto">
    <input
      v-model="search"
      type="text"
      placeholder="🔍 Search by name or role"
      class="w-full mb-6 p-3 rounded border border-gray-300 shadow focus:outline-none focus:ring-2 focus:ring-accent text-black"
    />

    <div v-if="loading" class="text-center py-6 text-black">Loading users...</div>
    <div v-else-if="error" class="text-center py-6 text-red-400">{{ error }}</div>
    <div v-else-if="filteredUsers.length === 0" class="text-center py-6 text-gray-300">No users found.</div>

    <div v-else class="grid grid-cols-1 sm:grid-cols-2 gap-6">
      <div
        v-for="(u, i) in filteredUsers"
        :key="u.id"
        :style="{ background: gradients[i % gradients.length] }"
        class="p-4 rounded-lg shadow-lg text-white transition hover:shadow-2xl hover:scale-105 cursor-pointer"
        @click="() => { userStore.setCurrent(u); emit('open', 'user-detail') }"
      >
        <div class="text-xl font-bold mb-1 truncate">{{ u.name }}</div>
        <div class="text-sm opacity-80 mb-2">{{ u.email }}</div>
        <div class="text-xs opacity-70">Role: {{ u.role }}</div>
        <div v-if="u.founder_id" class="text-xs opacity-60">Founder ID: {{ u.founder_id }}</div>
        <div v-if="u.investor_id" class="text-xs opacity-60">Investor ID: {{ u.investor_id }}</div>
      </div>
    </div>
  </div>
</template>