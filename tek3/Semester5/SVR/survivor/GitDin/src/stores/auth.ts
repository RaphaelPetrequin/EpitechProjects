import { defineStore } from 'pinia'
import { ref, computed } from 'vue'

export const useAuth = defineStore('auth', () => {
  const token = ref<string | null>(localStorage.getItem('auth_token'))
  const user = ref<{ name: string; email: string; role: string; startup_id: number; id: number } | null>(null)

  const isLoggedIn = computed(() => !!token.value)

  function setAuth(newToken: string, userData: { name: string; email: string; role: string; startup_id: number; id: number }) {
    token.value = newToken
    user.value = userData
    localStorage.setItem('auth_token', newToken)
    localStorage.setItem('auth_user', JSON.stringify(userData))
  }

  function loadFromStorage() {
    const savedUser = localStorage.getItem('auth_user')
    if (savedUser) user.value = JSON.parse(savedUser)
  }

  function logout() {
    token.value = null
    user.value = null
    localStorage.removeItem('auth_token')
    localStorage.removeItem('auth_user')
  }

  return { token, user, isLoggedIn, setAuth, loadFromStorage, logout }
})
