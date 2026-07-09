<template>
  <div class="card">
    <div class="text-sm font-semibold">{{ title }}</div>
    <div v-if="description" class="text-xs mt-1 text-text">{{ description }}</div>
    <div class="text-xs mt-2 italic opacity-70">Empty widget</div>
  </div>
</template>

<script setup lang="ts">
defineProps<{ title: string; description?: string }>()
</script>
