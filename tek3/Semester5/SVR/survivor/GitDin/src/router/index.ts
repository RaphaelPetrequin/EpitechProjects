import { createRouter, createWebHistory, type RouteRecordRaw } from 'vue-router'
import PublicLayout from '../layouts/PublicLayout.vue'
import CategoryPage from '../pages/CategoryPage.vue'
import CreateProject from '../components/widgets/projects/ProjectCreate.vue'
import UpdateProject from '../components/widgets/projects/ProjectUpdate.vue'


const routes: RouteRecordRaw[] = [
  // Redirection depuis la racine vers /home
  {
    path: '/',
    redirect: { name: 'category', params: { slug: 'home', projectId: 'welcome' } }
  },
  // Route pour les catégories génériques
  {
    path: '/:slug/:projectId',
    component: PublicLayout,
    children: [
      {
        path: '',
        name: 'category',
        component: CategoryPage,
        props: true
      }
    ]
  },
  {
    path: '/projects',
    name: 'projects',
    component: CategoryPage,
    props: { slug: 'projects', projectId: 'all' }
  },
  { path: '/:pathMatch(.*)*', redirect: '/' },
  {
    path: '/projects/create/new',
    name: 'CreateProject',
    component: CreateProject
  },
  { path: '/:pathMatch(.*)*', redirect: '/' },
  {
    path: '/projects/:id/update',
    name: 'UpdateProject',
    component: UpdateProject,
    props: true
  }
]

export default createRouter({
  history: createWebHistory(),
  routes
})
