<script setup lang="ts">
import { ref, onMounted, watch } from 'vue'
import { marked } from 'marked'
import apiService from "../../../api/apiService"

type NewsItem = {
  id: number
  news_date: string
  location: string
  title: string
  category: string
  description?: string
  startup_id?: number
}

const newsList = ref<NewsItem[]>([])
const selectedNews = ref<NewsItem | null>(null)
const showPopup = ref(false)
const popupRef = ref<HTMLElement | null>(null)

function formatDate(dateStr: string) {
  const d = new Date(dateStr)
  return d.toLocaleDateString('fr-FR', { day: '2-digit', month: '2-digit', year: '2-digit' })
}

async function fetchNews() {
  try {
    const res = await apiService.getNews()
    const data: NewsItem[] = res.data.user_news
    newsList.value = data.sort((a: NewsItem, b: NewsItem) => new Date(b.news_date).getTime() - new Date(a.news_date).getTime())
  } catch (e) {
    newsList.value = []
  }
}

function openNews(news: NewsItem) {
  selectedNews.value = news
  showPopup.value = true
}

function closePopup() {
  showPopup.value = false
  selectedNews.value = null
}

watch(showPopup, (val) => {
  if (val && popupRef.value) {
    popupRef.value.focus()
  }
})

onMounted(fetchNews)
</script>

<template>
  <section class="w-full h-full mb-0">
    <div
      class="shadow-bl rounded-none p-8 max-w-3xl mx-auto h-full flex flex-col"
      style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%); color: #222;"
    >
      <div class="flex items-center mb-6 shrink-0">
        <svg class="w-12 h-12 mr-4" fill="none" viewBox="0 0 48 48">
          <rect x="8" y="12" width="32" height="24" rx="4" fill="#fff" fill-opacity="0.8"/>
          <rect x="12" y="16" width="24" height="4" rx="2" fill="#a27eec"/>
          <rect x="12" y="22" width="18" height="3" rx="1.5" fill="#b678ed"/>
          <rect x="12" y="28" width="10" height="3" rx="1.5" fill="#f185b3"/>
        </svg>
        <h1 class="text-2xl font-bold text-black">Latest News</h1>
      </div>
      <div class="flex-1 min-h-0 overflow-y-auto flex flex-col gap-4 pr-2">
        <div
          v-for="news in newsList"
          :key="news.id"
          class="bg-white/70 rounded p-4 flex flex-col gap-1 shadow cursor-pointer hover:bg-white/90 transition"
          @click="openNews(news)"
          style="color: #222;"
        >
          <div class="flex items-center justify-between text-xs text-gray-600">
            <div class="flex flex-col">
              <span class="font-semibold text-black">{{ formatDate(news.news_date) }}</span>
              <span class="mt-2 px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">
                {{ news.category }}
              </span>
            </div>
            <span class="italic text-black">{{ news.location }}</span>
          </div>
          <div class="font-semibold text-black">{{ news.title }}</div>
        </div>
      </div>
    </div>

    <!-- Popup News Details -->
    <div
      v-if="showPopup && selectedNews"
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
            <span class="font-semibold text-black">{{ formatDate(selectedNews.news_date) }}</span>
            <span class="px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">{{ selectedNews.category }}</span>
            <span class="italic text-xs text-black">{{ selectedNews.location }}</span>
          </div>
          <h2 class="text-xl font-bold mb-2 text-black">{{ selectedNews.title }}</h2>
          <div
            v-if="selectedNews.description"
            class="prose prose-sm max-w-none"
            v-html="marked(selectedNews.description)"
            style="color: #222;"
          />
          <div v-else class="text-gray-500 italic">No description available.</div>
          <img
            :src="`${apiService.getNewsImageUrl(selectedNews.id)}`"
            alt="News Image"
            class="w-full h-auto my-4 rounded"
          />
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
html, body, #app {
  height: 100%;
  overflow: hidden;
}
.prose {
  /* Optionally, add markdown styling here or use @tailwindcss/typography */
}
@media (max-width: 640px) {
  .max-w-lg {
    max-width: 95vw !important;
  }
  .p-8 {
    padding: 1.25rem !important;
  }
}
.custom-scrollbar {
  scrollbar-width: none; /* Firefox */
  -ms-overflow-style: none; /* IE 10+ */
}
.custom-scrollbar::-webkit-scrollbar {
  width: 0px;
  background: transparent;
}
</style>