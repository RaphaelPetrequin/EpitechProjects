/** @type {import('tailwindcss').Config} */
export default {
  content: ['./index.html', './src/**/*.{vue,js,ts,jsx,tsx}, ./src/assets/theme.css'],
  theme: {
    extend: {
      colors: {
        panel: '#F6AEAE',
        border: '#F49C9C',
        fg: '#F18585',
        accent: '#d5ff2f',
        bg: '#F8CACF',
      },
    },
  },
  plugins: [],
}
