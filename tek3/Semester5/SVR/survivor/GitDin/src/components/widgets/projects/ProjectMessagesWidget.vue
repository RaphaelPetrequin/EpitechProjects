<script setup lang="ts">
import { ref, onMounted } from 'vue'
import apiService from '../../../api/apiService'
import { useAuth } from '../../../stores/auth'

type Message = {
  sender_id: number
  id: number
  content: string
  send_at: string
  stars: number
  startup_id: number
  sender_name: string
  sender_role: string
}

const props = defineProps<{ startupId: number }>()
const messages = ref<Message[]>([])
const newMessage = ref('')
const sending = ref(false)
const error = ref('')
const auth = useAuth()

function formatDate(dateStr: string) {
  // Expects YYYYMMDD
  if (!dateStr || dateStr.length !== 8) return dateStr
  return `${dateStr.slice(6, 8)}/${dateStr.slice(4, 6)}/${dateStr.slice(0, 4)}`
}

async function fetchMessages() {
  try {
    const res = apiService.getMessages(props.startupId)
    const data = await (await res).data
    messages.value = data.messages ?? []
  } catch (e) {
    messages.value = []
  }
}

async function sendMessage() {
  error.value = ''
  if (!newMessage.value.trim()) {
    error.value = 'Message cannot be empty.'
    return
  }
  sending.value = true
  try {
    await apiService.postMessage({
        content: newMessage.value,
        startup_id: props.startupId,
        stars:4,
        sender_id: auth.user?.id
    })
    newMessage.value = ''
    await fetchMessages()
  } catch (e) {
    error.value = 'Failed to send message.'
  }
  sending.value = false
}

onMounted(fetchMessages)
</script>

<template>
  <div class="mt-8 p-8 max-w-3xl mx-auto w-full">
    <h2 class="text-lg font-bold mb-4 text-jeb">Comments</h2>

    <!-- Add message form if connected -->
    <div v-if="auth.isLoggedIn" class="mb-6">
      <form @submit.prevent="sendMessage" class="flex flex-col gap-2">
        <textarea
          v-model="newMessage"
          rows="3"
          placeholder="Add a message..."
          class="p-3 rounded border border-gray-300 text-black focus:outline-none focus:ring-2 focus:ring-accent resize-none"
        />
        <div class="flex items-center gap-2">
          <button
            type="submit"
            class="px-4 py-1 rounded bg-jeb text-white font-bold shadow hover:bg-jeb/80 transition"
            :disabled="sending"
          >
            Send
          </button>
          <span v-if="error" class="text-xs text-red-500">{{ error }}</span>
        </div>
      </form>
    </div>
    <div v-else class="mb-6 text-xs text-gray-500">You must be logged in to post a message.</div>

    <div v-if="messages.length === 0" class="text-gray-500 text-sm">No messages yet.</div>
    <div v-else class="flex flex-col gap-4">
      <div
        v-for="msg in messages"
        :key="msg.id"
        class="bg-white/80 rounded-lg shadow p-4"
      >
        <div class="flex items-center gap-2 mb-2">
          <span class="font-semibold text-black">{{ msg.sender_name }}</span>
          <span class="px-2 py-0.5 rounded bg-purple-100 text-purple-800 text-xs font-bold">
            {{ msg.sender_role }}
          </span>
          <span class="text-xs text-gray-500 ml-2">{{ formatDate(msg.send_at) }}</span>
          <span v-if="msg.stars" class="ml-2 text-yellow-500 text-xs">★ {{ msg.stars }}</span>
        </div>
        <div class="text-sm text-black whitespace-pre-line">{{ msg.content }}</div>
      </div>
    </div>
  </div>
</template>