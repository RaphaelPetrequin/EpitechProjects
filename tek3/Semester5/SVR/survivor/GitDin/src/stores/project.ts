import { defineStore } from 'pinia'
import apiService from '../api/apiService'

export interface Founder {
  id: number
  name: string
  email: string
  startup_id: number
  image: string | null
}

export interface Project {
  id: number
  name: string
  legal_status: string
  address: string
  email: string
  phone: string
  created_at: string
  description: string
  website_url: string
  social_media_url: string
  project_status: string
  needs: string
  sector: string
  maturity: string
  founders: Founder[]
  needed_money: number
  funded_money: number
}

export const useProject = defineStore('project', {
  state: () => ({
    projects: [] as ReadonlyArray<Project>,
    currentId: null as number | null,
    current: null as Project | null,
  }),
  getters: {
    hasSelection: (s) => !!s.current,
    websiteLinks: (s) =>
      (s.current?.website_url ?? '')
        .split(',')
        .map((x) => x.trim())
        .filter(Boolean),
  },
  actions: {
    async loadAll() {
      const res = await apiService.getProjects()
      const data = res.data
      this.projects = data
      return data
    },
    async loadById(id: number) {
      const res = await apiService.getProjectById(id)
      const data = res.data
      this.projects = [data]
      this.current = data
      return data
    },
    setCurrentByName(name: string) {
      const found = this.projects.find((p) => p.name === name) ?? null
      this.current = found
    },
    setCurrentById(id: string) {
      const found = this.projects.find((p) => p.id === Number(id)) ?? null
      this.current = found
    },
    clear() {
      this.current = null
    },
  },
})
