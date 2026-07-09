<script setup lang="ts">
import { ref, computed } from 'vue'
import { useUserStore } from '../../../stores/user.ts'
import apiService from '../../../api/apiService'

const emit = defineEmits<{
  (e: 'back'): void
}>()

const editdIcon = '/edit.webp'
const userStore = useUserStore()

// Computed user fields
const currentUser = computed(() => userStore.current)
const name = computed(() => currentUser.value?.name ?? 'Unknown')
const email = computed(() => currentUser.value?.email ?? '—')
const role = computed(() => currentUser.value?.role ?? '—')
const founderId = computed(() => currentUser.value?.founder_id ?? null)
const investorId = computed(() => currentUser.value?.investor_id ?? null)

function initials(name: string) {
  return name.split(/\s+/).map(p => p[0]).join('').slice(0, 2).toUpperCase()
}

// Popup state
const showPopup = ref(false)
const editName = ref('')
const editEmail = ref('')
const editRole = ref('')
const saving = ref(false)
const errorMsg = ref<string | null>(null)

function openPopup() {
  editName.value = name.value
  editEmail.value = email.value
  editRole.value = role.value
  errorMsg.value = null
  showPopup.value = true
}

async function saveChanges() {
  if (!currentUser.value) return
  saving.value = true
  errorMsg.value = null
  try {
    await apiService.putUser(currentUser.value.id, {
      name: editName.value,
      email: editEmail.value,
      role: editRole.value
    })
    // Update user in store so UI refreshes
    userStore.setCurrent({
      ...currentUser.value,
      name: editName.value,
      email: editEmail.value,
      role: editRole.value
    })
    showPopup.value = false
  } catch (err) {
    console.error(err)
    errorMsg.value = 'Failed to save changes.'
  } finally {
    saving.value = false
  }
}
</script>

<template>
  <div
    class="w-full mx-auto shadow-bl p-8 grid gap-8 max-w-3xl"
    style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%);"
  >
    <!-- Back button -->
    <button
      class="self-start text-sm bg-white/20 rounded px-3 py-1 hover:bg-white/30 transition text-white"
      @click="emit('back')"
    >
      ← Back to users
    </button>

    <div class="flex items-center gap-4">
      <div
        class="relative w-16 h-16 overflow-hidden border border-white rounded-full flex items-center justify-center bg-white/20 text-white font-bold text-lg"
      >
        {{ initials(name) }}
      </div>
      <div class="flex-1">
        <div class="flex items-center gap-2">
          <div class="text-2xl font-bold text-white">{{ name }}</div>
          <button class="flex items-center" @click="openPopup">
            <img :src="editdIcon" alt="Edit" class="w-5 h-5 hover:opacity-80 transition" />
          </button>
        </div>
        <div class="text-sm opacity-80 text-white">{{ email }}</div>
      </div>
    </div>

    <div>
      <div class="text-lg font-bold mb-4 text-white">Role</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <p class="leading-relaxed opacity-90">{{ role }}</p>
      </div>
    </div>

    <div v-if="founderId || investorId">
      <div class="text-lg font-bold mb-4 text-white">Identifiers</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white space-y-1">
        <p v-if="founderId" class="opacity-90">Founder ID: {{ founderId }}</p>
        <p v-if="investorId" class="opacity-90">Investor ID: {{ investorId }}</p>
      </div>
    </div>

    <!-- Popup Modal -->
    <div
      v-if="showPopup"
      class="fixed inset-0 bg-black/50 flex items-center justify-center z-50"
    >
      <div
        class="bg-white rounded-xl shadow-xl p-6 w-[350px] grid gap-4 text-black text-center"
      >
        <h3 class="text-lg font-bold">Edit User</h3>

        <input
          v-model="editName"
          type="text"
          placeholder="Name"
          class="border p-2 rounded w-3/4 mx-auto focus:outline-none focus:ring-2 focus:ring-accent"
        />
        <input
          v-model="editEmail"
          type="email"
          placeholder="Email"
          class="border p-2 rounded w-3/4 mx-auto focus:outline-none focus:ring-2 focus:ring-accent"
        />
        <input
          v-model="editRole"
          type="text"
          placeholder="Role"
          class="border p-2 rounded w-3/4 mx-auto focus:outline-none focus:ring-2 focus:ring-accent"
        />

        <!-- Buttons -->
        <div class="flex justify-center gap-4 mt-4">
          <button class="px-4 py-2 rounded bg-gray-300 hover:bg-gray-400" @click="showPopup = false">
            Cancel
          </button>
          <button class="px-4 py-2 rounded bg-accent text-white hover:bg-accent/80" @click="saveChanges">
            Save
          </button>
        </div>
      </div>
    </div>
  </div>
</template>
