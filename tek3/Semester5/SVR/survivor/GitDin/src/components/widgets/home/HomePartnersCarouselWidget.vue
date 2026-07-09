<script setup lang="ts">
import { onMounted, ref, computed } from 'vue'
import { ChevronLeft, ChevronRight } from 'lucide-vue-next'
import { usePartners } from '../../../stores/partners'
import type { Partners } from '../../../stores/partners'

defineProps<{ widget?: any }>()

const partners = usePartners()
let hom_partners = ref<Partners[]>([])
let current_index = ref(0)
const currentPartner = computed(() => hom_partners.value[current_index.value])

onMounted(() => {
  if (partners.partners.length === 0) {
    partners.loadAll().then(() => {
      if (partners.partners.length > 0) {
        hom_partners.value = partners.partners.slice()
      }
    })
  } else {
    hom_partners.value = partners.partners.slice()
  }
})
function prev() {
  if (hom_partners.value.length === 0) return
  current_index.value = (current_index.value - 1 + hom_partners.value.length) % hom_partners.value.length
}

function next() {
  if (hom_partners.value.length === 0) return
  current_index.value = (current_index.value + 1) % hom_partners.value.length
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
      Our partners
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
      <div class="text-lg font-semibold mb-2 text-center break-words">{{ currentPartner?.name }}</div>
      <p class="text-sm opacity-80 mb-4 text-center break-words">{{ currentPartner?.description }}</p>
    </div>
    <div class="flex items-center justify-center text-xs text-gray-600">
      <span class="mt-2 px-2 py-0.5 rounded text-white text-xs font-bold">
          Partnership type:
      </span>
      <span class="mt-2 px-2 py-0.5 rounded bg-purple-200 text-purple-800 text-xs font-bold">
          {{ currentPartner?.partnership_type }}
      </span>
    </div>
  </div>
</template>