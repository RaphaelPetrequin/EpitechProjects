// stores/user.ts
import { defineStore } from 'pinia'
import type { Ref } from 'vue'
import { ref } from 'vue'

export type User = {
  id: number
  name: string
  email: string
  role: string
  founder_id: number | null
  investor_id: number | null
}

export const useUserStore = defineStore('user', () => {
  const current: Ref<User | null> = ref(null)

  function setCurrent(user: User) {
    current.value = user
  }

  return { current, setCurrent }
})
