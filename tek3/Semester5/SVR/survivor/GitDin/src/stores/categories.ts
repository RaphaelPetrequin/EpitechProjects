import { defineStore } from 'pinia'

export type Widget =
  | { id: string; type: 'default'; title?: string }
  | { id: string; type: 'projects-list'; title?: string }
  | { id: string; type: 'funding-progress'; title?: string }
  | { id: string; type: 'about-info'; title?: string }
  | { id: string; type: 'home-brief'; title?: string }
  | { id: string; type: 'home-carousel'; title?: string }
  | { id: string; type: 'home-partners-carousel'; title?: string }
  | { id: string; type: 'dashboard-kpi'; title?: string }
  | { id: string; type: 'news-list'; title?: string }
  | { id: string; type: 'events-list'; title?: string }
  | { id: string; type: 'delete-button'; title?: string}
  | { id: string; type: 'update-button'; title?: string}
  | { id: string; type: 'project-details'; title?: string }
  | { id: string; type: 'admin-user-management'; title?: string }
  | { id: string; type: 'project-messages'; title?: string }

type Category = {
  id: string
  slug: string
  name: string
  url_complement?: string
  widgets: Widget[]
}

// Public widgets
const PUBLIC_CATEGORIES: Category[] = [
  {
    id: 'home',
    slug: 'home',
    url_complement: "welcome",
    name: 'Home',
    widgets: [
      { id: 'home-brief', type: 'home-brief', title: 'Brief JEB Incubator' },
      { id: 'home-partners-carousel', type: 'home-partners-carousel', title: 'Our Partners' },
      { id: 'home-carousel', type: 'home-carousel', title: 'Featured Project' }
    ]
  },
  {
    id: 'projects',
    slug: 'projects',
    url_complement: "all",
    name: 'Projects',
    widgets: [
      { id: 'proj-list', type: 'projects-list', title: 'Projects' },
      { id: 'del-btn', type: 'delete-button', title: 'Delete'},
      { id: 'updt-btn', type: 'update-button', title: 'Upadte'},
      { id: 'proj-details', type: 'project-details', title: 'Project Details' },
      { id: 'proj-messages', type: 'project-messages', title: 'Project Messages' },
      { id: 'funding-prog-1', type: 'funding-progress', title: 'Funding Progress' },
    ]
  },
  {
    id: 'news',
    slug: 'news',
    url_complement: "recent",
    name: 'News',
    widgets: [
      { id: 'news-list', type: 'news-list', title: 'Latest News' }
    ]
  },
  {
    id: 'events',
    slug: 'events',
    url_complement: "recent",
    name: 'Events',
    widgets: [
      { id: 'events-list', type: 'events-list', title: 'Upcoming Events' }
    ]
  },
  {
    id: 'about',
    slug: 'about',
    url_complement: "info",
    name: 'About',
    widgets: [
      { id: 'about-info', type: 'about-info', title: 'About JEB Incubator' }
    ]
  }
]

// Admin widgets
const ADMIN_CATEGORIES: Category[] = [
  {
    id: 'dashboard',
    slug: 'dashboard',
    name: 'Dashboard',
    widgets: [
      { id: 'dashboard-kpi', type: 'dashboard-kpi', title: 'KPIs' }
    ]
  },
  {
    id: 'userManagement',
    slug: 'userManagement',
    name: 'User manager',
    widgets: [
      { id: 'admin-user-management', type: 'admin-user-management', title: 'userManagement' }
    ]
  },
]

// Startup widgets
const STARTUP_CATEGORIES: Category[] = [
  // Add your startup-specific widgets here
]

export const useCategories = defineStore('categories', {
  state: () => ({
    public: PUBLIC_CATEGORIES as Category[],
    admin: ADMIN_CATEGORIES as Category[],
    founder: STARTUP_CATEGORIES as Category[]
  }),
  actions: {
    getBySlug(slug: string) {
      return [...this.public, ...this.admin, ...this.founder].find(c => c.slug === slug) ?? null
    }
  }
})
