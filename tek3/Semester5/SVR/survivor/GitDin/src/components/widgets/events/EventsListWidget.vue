<script setup lang="ts">
import { ref, onMounted, watch } from 'vue'
import { marked } from 'marked'
import apiService from "../../../api/apiService"

type EventItem = {
  id: number
  name: string
  dates: string
  location: string
  description: string
  event_type: string
  target_audience: string
}

const eventsList = ref<EventItem[]>([])
const selectedEvent = ref<EventItem | null>(null)
const showPopup = ref(false)
const popupRef = ref<HTMLElement | null>(null)

function formatDate(dateStr: string) {
  const d = new Date(dateStr)
  return d.toLocaleDateString('fr-FR', { day: '2-digit', month: '2-digit', year: '2-digit' })
}

async function fetchEvents() {
  try {
    const res = await apiService.getEvents()
    const events: EventItem[] = res.data.events
    // Trie du plus proche au plus lointain
    eventsList.value = events.sort((a: EventItem, b: EventItem) => new Date(a.dates).getTime() - new Date(b.dates).getTime())
  } catch (e) {
    eventsList.value = []
  }
}

function openEvent(event: EventItem) {
  selectedEvent.value = event
  showPopup.value = true
}

function closePopup() {
  showPopup.value = false
  selectedEvent.value = null
}

onMounted(fetchEvents)

watch(showPopup, (val) => {
  if (val && popupRef.value) {
    popupRef.value.focus()
  }
})
</script>

<template>
  <section class="w-full mb-8 h-full">
    <div
      class="shadow-bl rounded-none p-8 max-w-3xl mx-auto h-full flex flex-col"
      style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%);"
    >
      <div class="flex items-center mb-6 shrink-0">
        <svg class="w-12 h-12 mr-4" fill="none" viewBox="0 0 48 48">
          <circle cx="24" cy="24" r="20" fill="#fff" fill-opacity="0.8"/>
          <rect x="16" y="20" width="16" height="8" rx="2" fill="#a27eec"/>
          <rect x="20" y="28" width="8" height="3" rx="1.5" fill="#f185b3"/>
        </svg>
        <h1 class="text-2xl font-bold text-white">Upcoming Events</h1>
      </div>
      <div class="flex-1 min-h-0 overflow-y-auto flex flex-col gap-4 pr-2 custom-scrollbar">
        <div
          v-for="event in eventsList"
          :key="event.id"
          class="bg-white/70 rounded p-4 flex flex-col gap-2 shadow cursor-pointer hover:bg-white/90 transition"
          style="color: #222;"
          @click="openEvent(event)"
        >
          <div class="flex items-center justify-between text-xs text-gray-600 mb-2">
            <div class="flex flex-col">
              <span class="font-semibold text-black">{{ formatDate(event.dates) }}</span>
              <span class="mt-4 px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">
                {{ event.event_type }}
              </span>
            </div>
            <span class="italic text-black">{{ event.location }}</span>
          </div>
          <div class="font-semibold text-black mb-1">{{ event.name }}</div>
          <div class="text-xs text-black mb-1">{{ event.description }}</div>
          <div class="text-xs text-gray-500 mb-1">Audience: {{ event.target_audience }}</div>
        </div>
      </div>
    </div>

    <!-- Popup Event Details -->
    <div
      v-if="showPopup && selectedEvent"
      class="fixed inset-0 z-50 flex items-center justify-center bg-black/40"
      @click.self="closePopup"
      tabindex="0"
      ref="popupRef"
    >
      <div
        class="bg-white rounded-lg shadow-xl w-full max-w-lg p-0 relative flex flex-col"
        :style="{
          maxHeight: '90vh',
          minHeight: '200px'
        }"
      >
        <button
          class="absolute top-3 right-3 text-gray-500 hover:text-gray-900 text-xl z-10"
          @click="closePopup"
        >×</button>
        <div class="p-8 flex-1 overflow-y-auto custom-scrollbar">
          <div class="mb-2 flex items-center gap-2 flex-wrap">
            <span class="font-semibold text-black">{{ formatDate(selectedEvent.dates) }}</span>
            <span class="px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">{{ selectedEvent.event_type }}</span>
            <span class="italic text-xs text-black">{{ selectedEvent.location }}</span>
          </div>
          <h2 class="text-xl font-bold mb-2 text-black">{{ selectedEvent.name }}</h2>
          <div
            v-if="selectedEvent.description"
            class="prose prose-sm max-w-none"
            v-html="marked(selectedEvent.description)"
            style="color: #222;"
          />
          <div v-else class="text-gray-500 italic">No description available.</div>
          <img
            v-if="selectedEvent.id"
            :src="apiService.getEventImageUrl(selectedEvent.id)"
            alt="Event Image"
            class="w-full h-auto my-4 rounded"
          />
          <div class="text-xs text-gray-500 mt-2">Audience: {{ selectedEvent.target_audience }}</div>
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.custom-scrollbar {
  scrollbar-width: none; /* Firefox */
  -ms-overflow-style: none; /* IE 10+ */
}
.custom-scrollbar::-webkit-scrollbar {
  width: 0px;
  background: transparent;
}
</style>