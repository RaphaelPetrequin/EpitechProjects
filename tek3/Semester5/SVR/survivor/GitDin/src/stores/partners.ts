import { defineStore } from 'pinia'
import apiService from '../api/apiService'

export interface Partners {
  id: number
  name: string
  legal_status: string
  address: string
  email: string
  phone: string
  created_at: string
  description: string
  partnership_type: string
}

export const usePartners = defineStore('partners', {
  state: () => ({
    partners: [] as ReadonlyArray<Partners>,
    currentId: null as number | null,
    current: null as Partners | null,
  }),
  getters: {
    hasSelection: (s) => !!s.current,
    legalStatus: (s) => s.current?.legal_status ?? '',
    address: (s) => s.current?.address ?? '',
    email: (s) => s.current?.email ?? '',
    phone: (s) => s.current?.phone ?? '',
    createdAt: (s) => s.current?.created_at ?? '',
    description: (s) => s.current?.description ?? '',
    partnershipType: (s) => s.current?.partnership_type ?? '',
  },
  actions: {
    async loadAll() {
      const res = await apiService.getPartners()
      const data = res.data
      this.partners = data.partners
      return data
    },
    clear() {
      this.current = null
    },
  },
})
