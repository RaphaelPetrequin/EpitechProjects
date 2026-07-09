<script setup lang="ts">
import { ref, computed, onMounted, watch } from 'vue'
import { useRoute } from 'vue-router'
import { useCategories, type Widget } from '../stores/categories'
import { useProject } from '../stores/project'
import { ArrowLeft } from 'lucide-vue-next'
import { useRouter } from 'vue-router'

import ProjectsListWidget from '../components/widgets/projects/ProjectsListWidget.vue'
import AboutInfoWidget from '../components/widgets/about/AboutInfoWidget.vue'
import HomeBriefWidget from '../components/widgets/home/HomeBriefWidget.vue'
import HomeProjectCarouselWidget from '../components/widgets/home/HomeCarouselWidget.vue'
import HomePartnersCarouselWidget from '../components/widgets/home/HomePartnersCarouselWidget.vue'
import LoginWidget from '../components/widgets/login/LoginWidget.vue'
import DashboardKpiWidget from '../components/widgets/admin/DashboardKpiWidget.vue'
import UserManagementWidget from '../components/widgets/admin/UserManagementWidget.vue'
import UserDetailWidget from '../components/widgets/admin/UserDetailWidget.vue'
import NewsListWidget from '../components/widgets/news/NewsListWidget.vue'
import EventsListWidget from '../components/widgets/events/EventsListWidget.vue'
import ProjectDeleteButtonWidget from '../components/widgets/projects/ProjectDeleteButtonWidget.vue'
import ProjectUpdateButton from '../components/widgets/projects/ProjectUpdateButton.vue'
import ProjectDetailsWidget from '../components/widgets/projects/ProjectDetailsWidget.vue'
import ProjectMessagesWidget from '../components/widgets/projects/ProjectMessagesWidget.vue'

import apiService from '../api/apiService'

const router = useRouter()

// Props & Emits
const props = defineProps<{ showLogin: boolean }>()
const emit = defineEmits<{ (e: 'update:showLogin', value: boolean): void }>()

// Local state to control login popup
const showLoginLocal = ref<boolean>(props.showLogin)

// Sync local state if prop changes
watch(() => props.showLogin, val => showLoginLocal.value = val)

// Route and stores
const route = useRoute()
const categories = useCategories()
const project = useProject()

const isProjectsPage = computed(() => route.params.slug === 'projects')

const showUserDetail = ref(false)
function handleUserOpen(slug: string) {
  if (slug === 'user-detail') showUserDetail.value = true
}

onMounted(async () => {
  const id = route.params.projectId as string | undefined
  if (project.projects.length === 0 && isProjectsPage.value && (!id || id === 'all' || isNaN(parseInt(id)))) {
    await project.loadAll()
  }
  else {
    if (id && !isNaN(parseInt(id))) {
      if (!project.projects.find(p => p.name === id)) {
        await project.loadById(Number(id))
      }
      project.setCurrentById(id)
    }
  }
  apiService.addView()
})

const hasSelection = computed(() => project.hasSelection)
const current = computed(() => categories.getBySlug(String(route.params.slug || '')))
const widgets = computed<Widget[]>(() => current.value?.widgets ?? [])
const title = computed(() =>
  isProjectsPage.value
    ? project.current?.name ?? 'Projects'
    : current.value?.name ?? 'Category'
)

function backToList() {
  project.clear()
  router.push({ name: 'category', params: { slug: 'projects', projectId: 'all' } })
}

watch(() => route.fullPath, () => {
  showLoginLocal.value = false
  emit('update:showLogin', false)
})
</script>

<template>
  <div class="grid gap-6 text-fg px-[30px] py-4 h-full">
    <div class="grid gap-6 relative px-2 lg:px-12">
      <LoginWidget
        :show="showLoginLocal"
        @close="
          showLoginLocal = false;
          emit('update:showLogin', false)
        "
      />

      <div class="max-w-3xl mx-auto w-full">
        <h2
          v-if="!(isProjectsPage && !hasSelection)"
          class="text-xl font-bold flex items-center gap-2 text-jeb"
        >
          <button
            v-if="isProjectsPage && hasSelection"
            @click="backToList"
            class="p-1 rounded hover:bg-border/20 focus:outline-none focus:ring-2 focus:ring-accent"
          >
            <ArrowLeft class="w-5 h-5" />
          </button>
          {{ title }}
        </h2>
      </div>

      <!-- Normal widgets -->
      <template v-if="isProjectsPage && !hasSelection">
        <ProjectsListWidget :widget="{ id: 'proj-list', type: 'projects-list' }" />
      </template>
      <template v-else>
        <template v-for="w in widgets" :key="w.id">
          <AboutInfoWidget v-if="w.type === 'about-info'" :widget="w" />
          <HomeBriefWidget v-else-if="w.type === 'home-brief'" :widget="w" />
          <ProjectsListWidget v-else-if="w.type === 'projects-list' && isProjectsPage && !hasSelection" :widget="w" />
          <ProjectDeleteButtonWidget v-else-if="w.type == 'delete-button'" :widget="w" />
          <ProjectUpdateButton v-else-if="w.type == 'update-button'" :widget="w" />
          <ProjectFundingWidget v-else-if="w.type === 'funding-progress'" :widget="w" />
          <HomePartnersCarouselWidget v-else-if="w.type === 'home-partners-carousel'" :widget="w" />
          <HomeProjectCarouselWidget v-else-if="w.type === 'home-carousel'" :widget="w" />
          <DashboardKpiWidget v-else-if="w.type === 'dashboard-kpi'" :widget="w" />

          <!-- ✅ User management + detail view toggle -->
          <UserManagementWidget
            v-else-if="w.type === 'admin-user-management' && !showUserDetail"
            :widget="w"
            @open="handleUserOpen"
          />
          <UserDetailWidget
            v-else-if="w.type === 'admin-user-management' && showUserDetail"
            @back="showUserDetail = false"
          />

          <NewsListWidget v-else-if="w.type === 'news-list'" :widget="w" />
          <EventsListWidget v-else-if="w.type === 'events-list'" :widget="w" />
          <ProjectDetailsWidget v-else-if="w.type === 'project-details'" :widget="w" />
          <ProjectMessagesWidget
            v-else-if="w.type === 'project-messages' && project.current?.id"
            :startupId="project.current.id"
          />
        </template>
      </template>
    </div>
  </div>
</template>
