<template>
  <aside
    :class="sidebarClass"
  >
    <nav class="p-2">
      <RouterLink
        v-for="cat in categories"
        :key="cat.slug"

        :to="{ name: 'category', params: { slug: cat.slug, projectId: cat?.url_complement } }"
        class="flex items-center px-2 py-1.5 rounded transition-colors"
        :class="isActive(cat.slug)
          ? 'text-fg font-semibold'
          : 'text-border hover:text-fg'"
      >
        <span class="truncate font-bold text-xs">{{ cat.name }}</span>
      </RouterLink>
    </nav>
  </aside>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { useRoute } from 'vue-router'
import { useCategories } from '../stores/categories'

const route = useRoute()
const store = useCategories()
const categories = computed(() => store.public)

const props = defineProps({
  mobile: { type: Boolean, default: false }
})

const sidebarClass = computed(() =>
  props.mobile
    ? 'fixed top-0 left-0 h-full bg-sidebar border-r border-border z-50 w-64' // mobile sidebar
    : 'fixed top-0 left-0 h-full bg-sidebar border-r border-border [box-shadow:4px_0_1000px_-2px_rgba(0,0,0,0.4)] sm:w-96 lg:w-[250px] hidden sm:block z-40' // desktop sidebar
)

function isActive(slug: string) {
  return route.params.slug === slug
}
</script>
