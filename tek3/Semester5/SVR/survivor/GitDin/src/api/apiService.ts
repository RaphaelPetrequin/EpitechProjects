import apiClient from './apiClient';

export default {
  getNews() {
    console.log("Fetching news from API");
    return apiClient.get('/news');
  },

  getNewsImage(id: number) {
    console.log(`Fetching news image ${id} from API`);
    return apiClient.get(`/news/${id}/image`, { responseType: 'blob' });
  },

  getEvents() {
    console.log("Fetching events from API");
    return apiClient.get('/events');
  },

  getEventImageUrl(id: number) {
    return `/api/events/${id}/image`;
  },

  getNewsImageUrl(id: number) {
    return `/api/news/${id}/image`;
  },

  addView() {
    console.log("Adding view to API");
    return apiClient.get('/dashboard/views/add');
  },

  postLogin(data: { email: string; password: string }) {
    console.log("Posting login data to API");
    return apiClient.post('/login', data);
  },

  postProject(data: {
    name: string;
    legal_status: string;
    address: string;
    email: string;
    phone: string;
    created_at: string;
    description: string;
    website_url: string;
    social_media_url: string;
    project_status: string;
    needs: string;
    sector: string;
    maturity: string;
  }) {
    return apiClient.post('/startups', data);
  },

  putProject(data: {
    id: number;
    name: string;
    legal_status: string;
    address: string;
    email: string;
    phone: string;
    created_at: string;
    description: string;
    website_url: string;
    social_media_url: string;
    project_status: string;
    needs: string;
    sector: string;
    maturity: string;
    needed_money: string;
    funded_money: string;
  }) {
    return apiClient.put('/startups', data)
  },

  deleteProject(id: number) {
    return apiClient.delete(`/remove/startups/${id}`)
  },

  getProjects() {
    console.log("Fetching projects from API");
    return apiClient.get('/startups/all');
  },

  getProjectById(id: number) {
    console.log(`Fetching project ${id} from API`);
    return apiClient.get(`/startups/${id}`);
  },

  getRecap(config = {}) {
    return apiClient.get('/dashboard/recap', config)
  },

  getUserAmount() {
    return apiClient.get('/users/amount');
  },

  getUsers() {
    return apiClient.get('/users');
  },

  getAverageDailyVisitor() {
    return apiClient.get('/dashboard/views/3/average');
  },

  getDailyVisitor() {
    return apiClient.get('/dashboard/views/7');
  },

  getTotalFund() {
    return apiClient.get('/dashboard/total_fund');
  },

  getTotalProjects() {
    return apiClient.get('/startups/amount');
  },

  getTotalInvestors() {
    return apiClient.get('/investors/amount');
  },

  getPartners() {
    return apiClient.get('/partners');
  },

  putUser(id: number, data: { name: string; email: string; role: string }) {
    return apiClient.put(`/users/${id}`, data);
  },

  getMessages(id : number) {
    return apiClient.get(`/messages/${id}`);
  },

  postMessage(data: {sender_id : number | undefined; content: string; stars : number; startup_id : number}) {
    console.log("Posting message to API: ", data);
    return apiClient.post(`/messages`,data);
  }
};