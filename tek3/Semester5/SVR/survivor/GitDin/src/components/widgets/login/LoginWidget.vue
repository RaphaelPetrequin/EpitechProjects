<script setup lang="ts">
import { ref, onMounted, onBeforeUnmount } from 'vue'
import { useAuth } from '../../../stores/auth.ts'
import apiService from '../../../api/apiService.ts';

const props = defineProps<{
  show: boolean
}>()

const emit = defineEmits<{
  (e: 'close'): void
  (e: 'login-success', user: any): void
}>()

const popupRef = ref<HTMLElement | null>(null)

const username = ref('')
const password = ref('')
const error = ref<string | null>(null)

function handleClickOutside(event: MouseEvent) {
  if (popupRef.value && !popupRef.value.contains(event.target as Node)) {
    emit('close')
  }
}

onMounted(() => {
  document.addEventListener('mousedown', handleClickOutside)
})

onBeforeUnmount(() => {
  document.removeEventListener('mousedown', handleClickOutside)
})

const auth = useAuth()

async function handleLogin() {
  error.value = null
  try {
    const response = await apiService.postLogin({
      email: username.value,
      password: password.value,
    });
    if (response.status !== 200) {
      throw new Error('Invalid credentials')
    }

    const data = await response.data;

    console.log('API response:', data)

    // Adapt to your API response
    if (data.token) {
      auth.setAuth(data.token, {
        name: data.name,
        email: data.email,
        role: data.role,
        startup_id: data.startup_id,
        id: data.id,
      })
    }

    emit('login-success', data)
    emit('close')

    window.location.reload()

  } catch (err: any) {
    error.value = err.message || 'Login failed'
  }
}
</script>

<template>
  <div
    v-if="props.show"
    class="fixed inset-0 flex items-center justify-center bg-black/30 z-40"
  >
    <!-- Popup -->
    <div
      ref="popupRef"
      class="bg-white border border-gray-300 rounded-lg shadow-lg
             w-80 p-6 relative z-50"
    >
      <!-- Close button -->
      <button
        @click="emit('close')"
        class="absolute top-2 right-2 text-gray-500 hover:text-gray-800"
      >
        ✕
      </button>

      <h2 class="text-lg font-bold mb-4 text-black">Login</h2>

      <input
        v-model="username"
        type="text"
        placeholder="Email"
        class="w-full mb-2 p-2 border rounded text-black"
      />
      <input
        v-model="password"
        type="password"
        placeholder="Password"
        class="w-full mb-4 p-2 border rounded text-black"
      />

      <button
        @click="handleLogin"
        class="w-full text-white py-2 rounded
               bg-gradient-to-r from-[#C174F2] to-[#F18585]
               hover:opacity-90 transition-opacity"
      >
        Login
      </button>

      <p v-if="error" class="text-red-500 text-sm mt-2">{{ error }}</p>
    </div>
  </div>
</template>
