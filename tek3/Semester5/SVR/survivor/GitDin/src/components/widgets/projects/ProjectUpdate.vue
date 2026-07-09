<script setup lang="ts">
import { ref} from 'vue'
import { useRoute, useRouter } from 'vue-router'
import api from '../../../api/apiService'
import Topbar from '../../Topbar.vue'

const route = useRoute()
const router = useRouter()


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
const needed_money = ref('')
const founded_money = ref('')

async function submitUpdate() {
  try {
    const projectId = Number(route.params.id)
    await api.putProject({
      id: projectId,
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
      needed_money: needed_money.value,
      funded_money: founded_money.value
    })
    alert('Project updated')
    router.push('/')
  } catch (err: any) {
    alert('Cannot update: ' + err.message)
  }
}
</script>

<template>
  <h1>""</h1>
  <h1>""</h1>
  <div class="max-w-3xl mx-auto p-6">
    <h1 class="text-2xl font-bold mb-4 text-[#C174F2]">
      Update project
    </h1>
    <Topbar />
    <div
      class="p-6 rounded-2xl shadow-lg"
      style="background: linear-gradient(135deg, #F18585, #F49C9C, #F6AEAE, #F8CACF, #EED5FB);"
    >
      <div class="flex flex-col gap-4 bg-white/70 p-6 rounded-xl backdrop-blur">
        <input v-model="name" type="text" placeholder="Project name" class="p-2 border rounded text-[#C174F2]"/>
        <textarea v-model="description" placeholder="Description" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="website_url" type="text" placeholder="Website link" class="p-2 border rounded text-[#C174F2]"/>
        <input v-model="social_media_url" type="text" placeholder="Social media" class="p-2 border rounded text-[#C174F2]"/>
        <button @click="submitUpdate" class="px-4 py-2 bg-purple-400 text-white rounded hover:bg-purple-500 transition">
          Update
        </button>
      </div>
    </div>
  </div>
</template>