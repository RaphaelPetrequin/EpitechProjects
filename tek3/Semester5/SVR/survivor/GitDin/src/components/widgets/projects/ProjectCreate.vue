<script setup lang="ts">
import { ref } from 'vue'
import { useRouter } from 'vue-router'
import api from '../../../api/apiService'
import Topbar from '../../Topbar.vue'
import Sidebar from '../../Sidebar.vue'

const name = ref('')
const legal_status = ref('')
const address = ref('')
const email = ref('')
const phone = ref('')
const created_at = ref(new Date().toISOString())
const description = ref('')
const website_url = ref('')
const social_media_url = ref('')
const project_status = ref('')
const needs = ref('')
const sector = ref('')
const maturity = ref('')

const router = useRouter()

async function submitProject() {
  try {
    await api.postProject({
      name: name.value,
      legal_status: legal_status.value,
      address: address.value,
      email: email.value,
      phone: phone.value,
      created_at: created_at.value,
      description: description.value,
      website_url: website_url.value,
      social_media_url: social_media_url.value,
      project_status: project_status.value,
      needs: needs.value,
      sector: sector.value,
      maturity: maturity.value,
    })
    alert('Project created')
    router.push('/projects/all')
  } catch (err: any) {
    alert(err?.message ?? 'Cannot create the project')
  }
}
</script>

<template>
  <Sidebar />
  <h1>""</h1>
  <h1>""</h1>
  <div class="max-w-3xl mx-auto p-6">
    <h1 class="text-2xl font-bold mb-4 text-[#C174F2]">
      Create a new project
    </h1>
    <Topbar />
    <div
      class="p-6 rounded-2xl shadow-lg"
      style="background: linear-gradient(135deg, #F18585, #F49C9C, #F6AEAE, #F8CACF, #EED5FB);"
    >
      <div class="flex flex-col gap-4 bg-white/70 p-6 rounded-xl backdrop-blur">
        <input v-model="name" type="text" placeholder="Project name" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="legal_status" type="text" placeholder="Legal status" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="address" type="text" placeholder="Address" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="email" type="email" placeholder="Email" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="phone" type="text" placeholder="Phone" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="created_at" type="date" placeholder="Creation date" class="p-2 border rounded text-[#C174F2]"/>
        <textarea v-model="description" placeholder="Description" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="website_url" type="text" placeholder="Website URL" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="social_media_url" type="text" placeholder="Social Media URL" class="p-2 border rounded text-[#C174F2]"/>
        <select v-model="project_status" class="p-2 border rounded text-[#C174F2]">
          <option disabled value="">Select project status</option>
          <option value="Early stage">Early stage</option>
          <option value="Growth">Growth</option>
          <option value="Scale-up">Scale-up</option>
          <option value="Seed">Seed</option>
        </select>
        <select v-model="needs" class="p-2 border rounded text-[#C174F2]">
          <option disabled value="">Select project needs</option>
          <option value="Funding">Funding</option>
          <option value="Mentorship">Mentorship</option>
          <option value="Strategic Partnerships">Strategic Partnerships</option>
          <option value="Talent Acquisition">Talent Acquisition</option>
        </select>
        <input v-model="sector" type="text" placeholder="Sector" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="maturity" type="text" placeholder="Maturity" class="p-2 border rounded text-[#C174F2]"/>
        <button
          @click="submitProject"
          class="px-4 py-2 bg-purple-400 text-white rounded hover:bg-purple-500 transition"
        >
          Create
        </button>
      </div>
    </div>
  </div>
</template>
