<script setup lang="ts">
import { computed } from 'vue'
import { useProject } from '../../../stores/project'

const project = useProject()

const description = computed(() => project.current?.description ?? '—')
const needs = computed(() => project.current?.needs ?? '—')
const founders = computed(() => project.current?.founders ?? [])
const needed = computed(() => project.current?.needed_money ?? 0)
const funded = computed(() => project.current?.funded_money ?? 0)
const pct = computed(() => {
  const n = Number(needed.value) || 0
  const f = Number(funded.value) || 0
  if (n <= 0) return 0
  return Math.min(100, Math.round((f / n) * 100))
})
const overfunded = computed(() => Number(funded.value) > Number(needed.value))
const socials = computed(() => (project.current?.social_media_url || project.current?.website_url) ? [project.current.social_media_url, project.current.website_url] : [])
const phone = computed(() => project.current?.phone ?? '')
const emails = computed(() => {
  const main = project.current?.email ? [project.current.email] : []
  const founderMails = (project.current?.founders ?? [])
    .map(f => f.email)
    .filter(Boolean)
  // Remove duplicates
  return Array.from(new Set([...main, ...founderMails]))
})

function fmt(n: number) {
  return new Intl.NumberFormat('en-US').format(n)
}
function initials(name: string) {
  return name.split(/\s+/).map(p => p[0]).join('').slice(0, 2).toUpperCase()
}
function onImgError(e: Event) {
  const img = e.target as HTMLImageElement
  img.style.display = 'none'
}
</script>

<template>
  <div
    class="w-full mx-auto shadow-bl p-8 grid gap-8 max-w-3xl"
    style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%);"
  >
    <!-- Description -->
    <div v-if="description && description !== '—'">
      <div class="text-lg font-bold mb-4 text-white">Description</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <p class="leading-relaxed whitespace-pre-line opacity-90">
          {{ description }}
        </p>
      </div>
    </div>

    <!-- Needs -->
    <div v-if="needs && needs !== '—'">
      <div class="text-lg font-bold mb-4 text-white">Needs</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <p class="leading-relaxed whitespace-pre-line opacity-90">
          {{ needs }}
        </p>
      </div>
    </div>

    <!-- Funding Progress -->
    <div v-if="(needed > 0 || funded > 0)">
      <div class="text-lg font-bold mb-4 text-white">Funding Progress</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <div class="flex items-center justify-between mb-2">
          <div class="opacity-80">
            £{{ fmt(funded) }} / £{{ fmt(needed) }}
            <span class="opacity-60">({{ pct }}%)</span>
          </div>
          <div v-if="overfunded" class="text-xs px-2 py-0.5 border border-border">
            Overfunded
          </div>
        </div>
        <div class="h-3 w-full bg-transparent border border-border overflow-hidden">
          <div
            class="h-full bg-white"
            :style="{ width: pct + '%', transition: 'width 600ms ease' }"
          />
        </div>
      </div>
    </div>

    <!-- Socials -->
    <div v-if="socials && socials.length">
      <div class="text-lg font-bold mb-4 text-white">Socials</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <ul class="space-y-1.5">
          <li v-for="(link, idx) in socials" :key="idx">
            <a
              :href="link"
              class="text-xs text-white hover:underline break-all"
              target="_blank"
              rel="noopener noreferrer"
            >
              {{ link }}
            </a>
          </li>
        </ul>
      </div>
    </div>

    <!-- Contacts -->
    <div v-if="(emails && emails.length) || phone">
      <div class="text-lg font-bold mb-4 text-white">Contacts</div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <ul class="space-y-2">
          <li v-if="emails && emails.length === 1">
            <span class="font-bold">Email: </span>
            <span>
              <a :href="`mailto:${emails[0]}`" class="hover:underline text-white">
                {{ emails[0] }}
              </a>
            </span>
          </li>
          <li v-else-if="emails && emails.length > 1">
            <span class="font-bold">Emails:</span>
            <ul class="ml-4 list-disc">
              <li v-for="mail in emails" :key="mail">
                <a :href="`mailto:${mail}`" class="hover:underline text-white">
                  {{ mail }}
                </a>
              </li>
            </ul>
          </li>
          <li v-if="phone">
            <span class="font-bold">Phone: </span>
            <span>
              <a :href="`tel:${phone}`" class="hover:underline text-white">
                {{ phone }}
              </a>
            </span>
          </li>
        </ul>
      </div>
    </div>

    <!-- Founders -->
    <div v-if="founders && founders.length">
      <div class="text-lg font-bold mb-4 text-white">
        Founders <span class="opacity-60">({{ founders.length }})</span>
      </div>
      <div class="bg-white/20 rounded-lg shadow p-6 text-sm text-white">
        <div class="flex flex-wrap justify-center gap-4">
          <div
            v-for="(f, i) in founders"
            :key="i"
            class="border border-border p-3 flex flex-col items-center text-center gap-2"
            style="min-width: 160px; max-width: 260px; flex: 1 0 160px;"
          >
            <div class="relative w-16 h-16 overflow-hidden border border-border flex items-center justify-center bg-panel">
              <img
                v-if="f.image"
                :src="f.image"
                :alt="f.name"
                class="absolute inset-0 w-full h-full object-cover"
                loading="lazy"
                @error="onImgError"
              />
              <span class="text-xs font-semibold text-fg">
                {{ initials(f.name || 'F') }}
              </span>
            </div>
            <div class="text-xs font-semibold truncate w-full" :title="f.name">{{ f.name }}</div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>