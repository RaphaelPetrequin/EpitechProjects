<script setup lang="ts">
import { computed, ref, onMounted } from 'vue'
import apiService from '../../../api/apiService'
import installIcon from '/install.webp'

type VisitorChartPoint = {
  label: string
  value: number
}

const userCount = ref<number | null>(null)
const avgDailyVisitors = ref<number | null>(null)
const visitorsData = ref<VisitorChartPoint[]>([])
const totalProjects = ref<number>(0)
const totalFundings = ref<number>(0)
const totalInvestors = ref<number>(0)


async function fetchRecap() {
  try {
    const res = await apiService.getRecap({
      responseType: 'blob',
    })

    if (res.status !== 200) throw new Error('Failed to fetch recap PDF')

    // Create a blob URL
    const fileURL = window.URL.createObjectURL(new Blob([res.data]))
    const fileLink = document.createElement('a')
    fileLink.href = fileURL
    fileLink.setAttribute('download', 'dashboard_recap.pdf')
    document.body.appendChild(fileLink)
    fileLink.click()
    fileLink.remove()

    // free memory
    window.URL.revokeObjectURL(fileURL)
  } catch (err) {
    console.error('Error downloading recap PDF:', err)
  }
}

onMounted(async () => {
  try {
    let res = await apiService.getUserAmount()
    if (res.status != 200) throw new Error('Failed to fetch user count')
    let data = await res.data
    userCount.value = data.user_amount

    res = await apiService.getAverageDailyVisitor()
    if (res.status != 200) throw new Error('Failed to fetch avg visitors')
    data = await res.data
    avgDailyVisitors.value = data.average

    res = await apiService.getDailyVisitor()
    if (res.status != 200) throw new Error('Failed to fetch daily visitors')
    data = await res.data
    visitorsData.value = data.map((d: { date: string; views: number }) => {
      const dateObj = new Date(d.date)
      const day = dateObj.getDate().toString().padStart(2, '0')
      const month = (dateObj.getMonth() + 1).toString().padStart(2, '0')
      return {
        label: `${day}/${month}`,
        value: d.views,
      }
    })
    .reverse()

    res = await apiService.getTotalProjects()
    if (res.status != 200) throw new Error('Failed to fetch projects')
    data = await res.data
    totalProjects.value = data.startup_amount

    res = await apiService.getTotalFund()
    if (res.status != 200) throw new Error('Failed to fetch fundings')
    data = await res.data
    totalFundings.value = data.total_funded

    res = await apiService.getTotalInvestors()
    if (res.status != 200) throw new Error('Failed to fetch investors')
    data = await res.data
    totalInvestors.value = data.investor_amount

  } catch (err) {
    console.error(err)
  }
})

// Graph
const svgWidth = 1000
const svgHeight = 200
const maxY = 10
const minY = 160

const valuePadding = 10
const maxValue = computed(() => {
  if (!visitorsData.value.length) return 0
  return Math.max(...visitorsData.value.map(v => v.value)) + valuePadding
})
const minValue = computed(() => {
  if (!visitorsData.value.length) return 0
  return Math.max(0, Math.min(...visitorsData.value.map(v => v.value)) - valuePadding)
})

function pointX(i: number) {
  return 60 + i * ((svgWidth - 120) / (visitorsData.value.length - 1 || 1))
}
function pointY(val: number) {
  if (maxValue.value === minValue.value) return minY
  return minY - ((val - minValue.value) / (maxValue.value - minValue.value)) * (minY - maxY)
}

const linePoints = computed(() =>
  visitorsData.value.map((v, i) => `${pointX(i)},${pointY(v.value)}`).join(' ')
)
</script>

<template>
  <div
    class="w-full mx-auto shadow-bl p-8 grid gap-8 max-w-3xl relative"
    style="background: linear-gradient(35deg, #754f8d 0%, #f185b3 50%, #fae0ab 100%);"
  >
    <img
      :src="installIcon"
      alt="Download Dashboard Recap"
      @click="fetchRecap"
      class="absolute top-5 right-5 w-5 h-5 cursor-pointer hover:opacity-80"
    />

    <!-- General KPIs -->
    <div>
      <div class="text-lg font-bold mb-4 text-white">General KPIs</div>
      <div class="grid grid-cols-1 sm:grid-cols-2 gap-4">
        <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full">
          <div class="text-2xl font-bold text-white">{{ userCount }}</div>
          <div class="text-xs opacity-80 text-white">User count</div>
        </div>
        <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full">
          <div class="text-2xl font-bold text-white">{{ avgDailyVisitors }}</div>
          <div class="text-xs opacity-80 text-white">Average daily visitors</div>
        </div>
      </div>
    </div>

    <!-- Visitors Graph -->
    <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full">
      <div class="text-lg font-bold text-white mb-0">Daily visitors</div>
      <div class="w-full">
        <svg :width="svgWidth" :height="svgHeight" viewBox="0 0 1000 200" class="w-full h-40">
          <!-- Horizontal Lines -->
          <line v-for="y in [60, 100, 140, 160]" :key="y"
            x1="60" :y1="y" x2="940" :y2="y"
            stroke="#fff" stroke-width="1" opacity="0.2"/>
          <!-- Curve -->
          <polyline
            :points="linePoints"
            fill="none"
            stroke="#fff"
            stroke-width="2"
            stroke-linecap="round"
            stroke-linejoin="round"
          />
          <!-- Points -->
          <circle
            v-for="(v, i) in visitorsData"
            :key="i"
            :cx="pointX(i)"
            :cy="pointY(v.value)"
            r="6"
            fill="#fff"
            opacity="0.8"
          />
          <!-- Labels date -->
          <text
            v-for="(v, i) in visitorsData"
            :key="'label'+i"
            :x="pointX(i)"
            y="190"
            text-anchor="middle"
            font-size="14"
            fill="#fff"
            opacity="0.8"
          >{{ v.label }}</text>
          <!-- Values -->
          <text
            v-for="(v, i) in visitorsData"
            :key="'val'+i"
            :x="pointX(i)"
            :y="pointY(v.value) - 12"
            text-anchor="middle"
            font-size="14"
            fill="#fff"
            opacity="0.8"
          >{{ v.value }}</text>
        </svg>
      </div>
    </div>

    <!-- Projects -->
    <div>
      <div class="text-lg font-bold mb-4 text-white">Projects</div>
      <div class="grid grid-cols-1 sm:grid-cols-2 gap-4">
        <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full">
          <div class="text-2xl font-bold text-white">{{ totalProjects }}</div>
          <div class="text-xs opacity-80 text-white">In progress</div>
        </div>
        <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full">
          <div class="text-2xl font-bold text-white">{{ totalInvestors }}</div>
          <div class="text-xs opacity-80 text-white">Investors</div>
        </div>
        <!-- Centered by spanning both columns -->
        <div class="bg-white/20 rounded-lg shadow p-6 flex flex-col items-center w-full sm:col-span-2">
          <div class="text-2xl font-bold text-white">£{{ totalFundings.toLocaleString() }}</div>
          <div class="text-xs opacity-80 text-white">Total fundings</div>
        </div>
      </div>
    </div>
  </div>
</template>