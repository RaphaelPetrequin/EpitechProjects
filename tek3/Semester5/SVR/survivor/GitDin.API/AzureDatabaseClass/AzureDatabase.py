##
## EPITECH PROJECT, 2025
## GitDin.API
## File description:
## AzureDatabase
##

import logging
import os
import pyodbc
from dotenv import load_dotenv
from datetime import datetime, timedelta

#Chargement du .env si en dev
if os.path.exists("secrets.env"):
    load_dotenv("secrets.env")

#region Table names
TABLE_INVESTOR = "Investor"
TABLE_NEWS = "News"
TABLE_EVENT = "Event"
TABLE_PARTNER = "Partner"
TABLE_STARTUP = "Startup"
TABLE_USER = "UserAcc"
TABLE_VIEWS = "WebSiteViews"
TABLE_FOUNDER = "Founder"
TABLE_MESSAGE = "Message"

#endregion


#region AzureDatabaseClass

class AzureDatabaseClass:
    def __init__(self):
        self.azure_server = 'gitdinserver.database.windows.net,1433'
        self.azure_db = 'GitBinSqlDatabase'
        self.username = os.getenv('SA_DB_USERNAME')
        self.password = os.getenv('SA_DB_PASSWORD')
        self.driver = '{ODBC Driver 18 for SQL Server}'

        self.conn = None
        self.cursor = None

    def connect(self):
        """Ouvre une connexion à Azure SQL"""
        try:
            self.conn = pyodbc.connect(
                f'DRIVER={self.driver};'
                f'SERVER={self.azure_server};'
                f'DATABASE={self.azure_db};'
                f'UID={self.username};'
                f'PWD={self.password};'
                f'Encrypt=yes;TrustServerCertificate=no;Connection Timeout=30;'
            )
            self.cursor = self.conn.cursor()
            print("Connection is a success!")
        except Exception as e:
            print("Connection error:", e)

    def close(self):
        """Closes the connection properly"""
        if self.cursor:
            self.cursor.close()
        if self.conn:
            self.conn.close()

#region Investor
    def get_investors(self):
        """Return all investors from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_INVESTOR}")
        rows = self.cursor.fetchall()
        investors = []
        for row in rows:
            investors.append({
                "id": row.id,
                "name": row.name,
                "legal_status": row.legal_status,
                "address": row.address,
                "email": row.email,
                "phone": row.phone,
                "created_at": row.created_at,
                "description": row.description,
                "investor_type": row.investor_type,
                "investment_focus": row.investment_focus
            })
        self.conn.commit()
        return investors
    
    def upsert_investor(self, investor : dict):
        """Insert or update an investor in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_INVESTOR} WHERE id = ?", (investor['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.cursor.execute(f"""
                UPDATE {TABLE_INVESTOR}
                SET name = ?, legal_status = ?, address = ?, email = ?, phone = ?, created_at = ?, description = ?, investor_type = ?, investment_focus = ?
                WHERE id = ?
            """, (
                investor['name'],
                investor.get('legal_status', None),
                investor.get('address', None),
                investor['email'],
                investor.get('phone', None),
                investor.get('created_at', None),
                investor.get('description', None),
                investor.get('investor_type', None),
                investor.get('investment_focus', None),
                investor['id']
            ))
        else:
            self.cursor.execute(f"""
                INSERT INTO {TABLE_INVESTOR} (id, name, legal_status, address, email, phone, created_at, description, investor_type, investment_focus)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            """, (
                investor['id'],
                investor['name'],
                investor.get('legal_status', None),
                investor.get('address', None),
                investor['email'],
                investor.get('phone', None),
                investor.get('created_at', None),
                investor.get('description', None),
                investor.get('investor_type', None),
                investor.get('investment_focus', None)
            ))
        self.conn.commit()

    def get_investors_amount(self):
        """Return the total number of investors in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_INVESTOR}")
        count = self.cursor.fetchone()[0]
        self.conn.commit()
        return count
#endregion

#region News
    def get_news(self):
        """Return all news from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_NEWS}")
        rows = self.cursor.fetchall()
        news = []
        for row in rows:
            news.append({
                "news_date": row.news_date,
                "location": row.location,
                "title": row.title,
                "category": row.category,
                "startup_id": row.startup_id,
                "description": row.description,
                "id": row.id
            })
        self.conn.commit()
        return news

    def upsert_news(self, news : dict):
        """Insert or update a news in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_NEWS} WHERE id = ?", (news['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.cursor.execute(f"""
                UPDATE {TABLE_NEWS}
                SET news_date = ?, location = ?, title = ?, category = ?, startup_id = ?, description = ?
                WHERE id = ?
            """, (
                news.get('news_date', None),
                news.get('location', None),
                news['title'],
                news.get('category', None),
                news.get('startup_id', None),
                news["description"],
                news['id']
            ))
        else:
            self.cursor.execute(f"""
                INSERT INTO {TABLE_NEWS} (id, news_date, location, title, category, startup_id, description)
                VALUES (?, ?, ?, ?, ?, ?, ?)
            """, (
                news['id'],
                news.get('news_date', None),
                news.get('location', None),
                news['title'],
                news.get('category', None),
                news.get('startup_id', None),
                news["description"]
            ))
        self.conn.commit()

#endregion

#region Events
    def get_events(self):
        """Return all events from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_EVENT}")
        rows = self.cursor.fetchall()
        events = []
        for row in rows:
            events.append({
                "id": row.id,
                "name": row.name,
                "dates": row.dates,
                "location": row.location,
                "description": row.description,
                "event_type": row.event_type,
                "target_audience": row.target_audience
            })
        self.conn.commit()
        return events
    
    def upsert_events(self, events):
        """Insert or update an event in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_EVENT} WHERE id = ?", (events['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.cursor.execute(f"""
                UPDATE {TABLE_EVENT}
                SET name = ?, dates = ?, location = ?, description = ?, event_type = ?, target_audience = ?
                WHERE id = ?
            """, (
                events['name'],
                events['dates'],
                events['location'],
                events['description'],
                events['event_type'],
                events['target_audience'],
                events['id']
            ))
        else:
            self.cursor.execute(f"""
                INSERT INTO {TABLE_EVENT} (id, name, dates, location, description, event_type, target_audience)
                VALUES (?, ?, ?, ?, ?, ?, ?)
            """, (
                events['id'],
                events['name'],
                events['dates'],
                events['location'],
                events['description'],
                events['event_type'],
                events['target_audience']
            ))
        self.conn.commit()
#endregion

#region Partners
    def get_partners(self):
        """Return all partners from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_PARTNER}")
        rows = self.cursor.fetchall()
        partners = []
        for row in rows:
            partners.append({
                "id": row.id,
                "name": row.name,
                "legal_status": row.legal_status,
                "address": row.address,
                "email": row.email,
                "phone": row.phone,
                "created_at": row.created_at,
                "description": row.description,
                "partnership_type": row.partnership_type
            })
        self.conn.commit()
        return partners
    
    def upsert_partner(self, partner : dict):
        """Insert or update a partner in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_PARTNER} WHERE id = ?", (partner['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.cursor.execute(f"""
                UPDATE {TABLE_PARTNER}
                SET name = ?, legal_status = ?, address = ?, email = ?, phone = ?, created_at = ?, description = ?, partnership_type = ?
                WHERE id = ?
            """, (
                partner['name'],
                partner.get('legal_status', None),
                partner.get('address', None),
                partner['email'],
                partner.get('phone', None),
                partner.get('created_at', None),
                partner.get('description', None),
                partner.get('partnership_type', None),
                partner['id']
            ))
        else:
            self.cursor.execute(f"""
                INSERT INTO {TABLE_PARTNER} (id, name, legal_status, address, email, phone, created_at, description, partnership_type)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
            """, (
                partner['id'],
                partner['name'],
                partner['legal_status'],
                partner['address'],
                partner['email'],
                partner['phone'],
                partner['created_at'],
                partner['description'],
                partner['partnership_type']
            ))
        self.conn.commit()
#endregion

#region Startups
    def get_startup_amount(self):
        """Return the total number of startups in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_STARTUP}")
        count = self.cursor.fetchone()[0]
        self.conn.commit()
        return count
    
    def get_startup_by_id(self, startup_id):
        """ Returns a startup based on its ID. """
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_STARTUP} WHERE id = ?", (startup_id,))
        row = self.cursor.fetchone()
        if not row:
            return None
        founders = self.get_startup_founders(row.id)
        startup = {
            "id": row.id,
            "name": row.name,
            "legal_status": row.legal_status,
            "address": row.address,
            "email": row.email,
            "phone": row.phone,
            "created_at": row.created_at,
            "description": row.description,
            "website_url": row.website_url,
            "social_media_url": row.social_media_url,
            "project_status": row.project_status,
            "needs": row.needs,
            "sector": row.sector,
            "maturity": row.maturity,
            "needed_money": row.needed_money,
            "funded_money": row.funded_money,
            "founders": founders
        }
        self.conn.commit()
        return startup
    
    def get_startup_by_status(self, status):
        """ Returns startups based on their status. """
        if not self.cursor:
            self.connect()
        status_dict = {
            "all": None,
            "seed": "Seed",
            "early": "Early Stage",
            "growth": "Growth",
            "scale": "Scale-up"
        }
        if status not in status_dict:
            return []
        if status_dict[status] is None:
            self.cursor.execute(f"SELECT * FROM {TABLE_STARTUP}")
        else:
            self.cursor.execute(f"""
                SELECT * FROM {TABLE_STARTUP}
                WHERE project_status = ?
            """, (status_dict[status],))
        rows = self.cursor.fetchall()
        startups = []
        for row in rows:
            founders = self.get_startup_founders(row.id)
            startups.append({
                "id": row.id,
                "name": row.name,
                "legal_status": row.legal_status,
                "address": row.address,
                "email": row.email,
                "phone": row.phone,
                "created_at": row.created_at,
                "description": row.description,
                "website_url": row.website_url,
                "social_media_url": row.social_media_url,
                "project_status": row.project_status,
                "needs": row.needs,
                "sector": row.sector,
                "maturity": row.maturity,
                "needed_money": row.needed_money,
                "funded_money": row.funded_money,
                "founders": founders
            })
        self.conn.commit()
        return startups
    
    def get_startup_founders(self, startup_id):
        """Return all founders of a specific startup from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"""SELECT s.id, s.name, u.email FROM {TABLE_FOUNDER} s
                            JOIN {TABLE_USER} u ON s.id = u.founder_id
                            WHERE s.startup_id = ?""", (startup_id,))
        rows = self.cursor.fetchall()
        founders = []
        for row in rows:
            founders.append({
                "id": row.id,
                "name": row.name,
                "email": row.email,
                "startup_id": startup_id
            })
        self.conn.commit()
        return founders
    
    def delete_startup(self, startup_id: int):
        """Delete a startup from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"DELETE FROM {TABLE_STARTUP} WHERE id = ?", (startup_id,))
        self.cursor.execute(f"""DELETE FROM {TABLE_FOUNDER}
                            OUTPUT DELETED.id, DELETED.name
                            WHERE startup_id = ?""", (startup_id,))
        deleted_founders = self.cursor.fetchall()
        logging.info(f"Deleted founders: {deleted_founders}")
        for founder in deleted_founders:
            self.cursor.execute(f"UPDATE {TABLE_USER} SET founder_id = NULL WHERE founder_id = ?", (founder.id,))
        self.conn.commit()
    
    def create_startup(self, startup : dict):
        """Create a new startup in the database, used in the bulk post"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SET IDENTITY_INSERT {TABLE_STARTUP} ON;")
        self.cursor.execute(f"""
            INSERT INTO {TABLE_STARTUP} (id, name, legal_status, address, email, phone, created_at, description, website_url, social_media_url, project_status, needs, sector, maturity, needed_money, funded_money)
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            """, (
            startup['id'],
            startup['name'],
            startup.get('legal_status', None),
            startup.get('address', None),
            startup['email'],
            startup.get('phone', None),
            startup.get('created_at', None),
            startup.get('description', None),
            startup.get('website_url', None),
            startup.get('social_media_url', None),
            startup.get('project_status', None),
            startup.get('needs', None),
            startup.get('sector', None),
            startup.get('maturity', None),
            startup.get('needed_money', None),
            startup.get('funded_money', None)
            ))
        self.cursor.execute(f"SET IDENTITY_INSERT {TABLE_STARTUP} OFF;")
        self.conn.commit()

    def create_startup_without_id(self, startup : dict) -> int :
        """Only work in the normal create startup and return the new id"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"""
            INSERT INTO {TABLE_STARTUP} (name, legal_status, address, email, phone, created_at, description, website_url, social_media_url, project_status, needs, sector, maturity, needed_money, funded_money)
            OUTPUT INSERTED.id
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            """, (
            startup['name'],
            startup.get('legal_status', None),
            startup.get('address', None),
            startup['email'],
            startup.get('phone', None),
            startup.get('created_at', None),
            startup.get('description', None),
            startup.get('website_url', None),
            startup.get('social_media_url', None),
            startup.get('project_status', None),
            startup.get('needs', None),
            startup.get('sector', None),
            startup.get('maturity', None),
            startup.get('needed_money', None),
            startup.get('funded_money', None)
            ))
        id = self.cursor.fetchone()[0]
        self.conn.commit()
        return id

    def update_startup(self, startup : dict):
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"""
                UPDATE {TABLE_STARTUP}
                SET name = ?, legal_status = ?, address = ?, email = ?, phone = ?, created_at = ?, description = ?, website_url = ?, social_media_url = ?, project_status = ?, needs = ?, sector = ?, maturity = ?, needed_money = ?, funded_money = ?
                WHERE id = ?
            """, (
                startup['name'],
                startup.get('legal_status', None),
                startup.get('address', None),
                startup['email'],
                startup.get('phone', None),
                startup.get('created_at', None),
                startup.get('description', None),
                startup.get('website_url', None),
                startup.get('social_media_url', None),
                startup.get('project_status', None),
                startup.get('needs', None),
                startup.get('sector', None),
                startup.get('maturity', None),
                startup.get('needed_money', None),
                startup.get('funded_money', None),
                startup['id']
            ))
        self.conn.commit()

    def upsert_startup(self, startup : dict):
        """Insert or update a startup in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_STARTUP} WHERE id = ?", (startup['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.update_startup(startup)
        else:
            self.create_startup(startup)
        self.conn.commit()
#endregion

#region Founders
    def upsert_founder(self, founder):
        """Insert or update a founder in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_FOUNDER} WHERE id = ?", (founder['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.cursor.execute(f"""
                UPDATE {TABLE_FOUNDER}
                SET name = ?, startup_id = ?
                WHERE id = ?
            """, (
                founder['name'],
                founder['startup_id'],
                founder['id']
            ))
        else:
            self.cursor.execute(f"""
                INSERT INTO {TABLE_FOUNDER} (id, name, startup_id)
                VALUES (?, ?, ?)
            """, (
                founder['id'],
                founder['name'],
                founder['startup_id']
            ))
        self.conn.commit()
#endregion

#region Users
    def get_users(self):
        """Return all users from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_USER}")
        rows = self.cursor.fetchall()
        users = []
        for row in rows:
            users.append({
                "id": row.id,
                "name": row.name,
                "email": row.email,
                "role": row.role,
                "founder_id": row.founder_id,
                "investor_id": row.investor_id
            })
        self.conn.commit()
        return users
    
    def get_user_by_id(self, id):
        """Return a user by id from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT role, name, hash, founder_id FROM {TABLE_USER} WHERE id = ?", (id,))
        row = self.cursor.fetchone()
        self.conn.commit()
        if row:
            if row.founder_id is not None:
                self.cursor.execute(f"SELECT startup_id FROM {TABLE_FOUNDER} WHERE id = ?", (row.founder_id,))
                founder_row = self.cursor.fetchone()
                self.conn.commit()
                if founder_row:
                    return {
                        "id": id,
                        "name": row.name,
                        "role": row.role,
                        "hash": row.hash,
                        "founder_id": row.founder_id,
                        "startup_id": founder_row.startup_id
                    }
            return {
                "id": id,
                "name": row.name,
                "role": row.role,
                "hash": row.hash,
                "founder_id": row.founder_id,
                "startup_id": None
            }
        return None

    def get_user_by_email(self, email):
        """Return a user by email from the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT role, name, hash, founder_id, id FROM {TABLE_USER} WHERE email = ?", (email,))
        row = self.cursor.fetchone()
        self.conn.commit()
        if row:
            if row.founder_id is not None:
                self.cursor.execute(f"SELECT startup_id FROM {TABLE_FOUNDER} WHERE id = ?", (row.founder_id,))
                founder_row = self.cursor.fetchone()
                self.conn.commit()
                if founder_row:
                    return {
                        "email": email,
                        "name": row.name,
                        "role": row.role,
                        "hash": row.hash,
                        "founder_id": row.founder_id,
                        "startup_id": founder_row.startup_id,
                        "id": row.id
                    }
            return {
                "email": email,
                "name": row.name,
                "role": row.role,
                "hash": row.hash,
                "founder_id": row.founder_id,
                "startup_id": None,
                "id": row.id
            }
        return None

    def get_user_amount(self):
        """Return the total number of users in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_USER}")
        count = self.cursor.fetchone()[0]
        self.conn.commit()
        return count
    
    def get_users(self):
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM {TABLE_USER}")
        rows = self.cursor.fetchall()
        users = []
        for row in rows:
            users.append({
                "id": row.id,
                "name": row.name,
                "email": row.email,
                "role": row.role,
                "founder_id": row.founder_id,
                "investor_id": row.investor_id
            })
        self.conn.commit()
        return users

    def update_user(self, user, id):
        """Update a user in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"""
                UPDATE {TABLE_USER}
                SET name = ?, email = ?, founder_id = ?, investor_id = ?, role = ?
                WHERE id = ?
            """, (
                user['name'],
                user['email'],
                user.get('founder_id', None),
                user.get('investor_id', None),
                user['role'],
                id
            ))
        self.conn.commit()

    def upsert_user(self, user):
        """Insert or update a user in the database"""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_USER} WHERE id = ?", (user['id'],))
        exists = self.cursor.fetchone()[0] > 0

        if exists:
            self.update_user(user, user['id'])
        else:
            self.cursor.execute("""
                INSERT INTO UserAcc (id, name, email, founder_id, investor_id, role)
                VALUES (?, ?, ?, ?, ?, ?)
            """, (
                user['id'],
                user['name'],
                user['email'],
                user.get('founder_id', None),
                user.get('investor_id', None),
                user['role']
            ))
        self.conn.commit()

#endregion

#region Dashboard
    def add_dashboard_today_view(self):
        """ Adds a view for today if it doesn't already exist. If it exists, increments the counter by 1."""
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT COUNT(*) FROM {TABLE_VIEWS} WHERE CAST(View_Date AS DATE) = CAST(GETDATE() AS DATE)")
        exists = self.cursor.fetchone()[0] > 0
        if not exists:
            self.cursor.execute(f"INSERT INTO {TABLE_VIEWS} (View_Date, Counter) VALUES (GETDATE(), 1)")
        else:
            self.cursor.execute(f"UPDATE {TABLE_VIEWS} SET Counter = Counter + 1 WHERE CAST(View_Date AS DATE) = CAST(GETDATE() AS DATE)")
        self.conn.commit()

    def get_dashboard_views(self, amount):
        """ Returns the number of views for the past 'amount' days, including today. """
        if not self.cursor:
            self.connect()
        views = []
        for i in range(amount):
            self.cursor.execute(f"""
                SELECT Counter FROM {TABLE_VIEWS}
                WHERE CAST(View_Date AS DATE) = CAST(DATEADD(DAY, -?, GETDATE()) AS DATE)
            """, (i,))
            fetched_data = self.cursor.fetchone()
            if fetched_data is None:
                count = 0
            else:
                count = fetched_data[0]
            views.append({
                "date": f"{(datetime.now() - timedelta(days=i)).strftime('%Y-%m-%d')}",
                "views": count
            })
        self.conn.commit()
        return views
    
    def get_dashboard_views_average(self, amount):
        """ Returns the average number of views for the past 'amount' days, including today."""
        if not self.cursor:
            self.connect()
        counter = 0
        for i in range(amount):
            self.cursor.execute(f"""
                SELECT Counter FROM {TABLE_VIEWS}
                WHERE CAST(View_Date AS DATE) = CAST(DATEADD(DAY, -?, GETDATE()) AS DATE)
            """, (i,))
            fetched_data = self.cursor.fetchone()
            if fetched_data is None:
                count = 0
            else:
                count = fetched_data[0]
            counter += count
        average = counter / amount if amount > 0 else 0
        self.conn.commit()
        return int(average * 100) / 100


    def get_total_views(self):
        """ Returns the total number of views in the database. """
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT SUM(Counter) FROM {TABLE_VIEWS}")
        total_views = self.cursor.fetchone()[0]
        if total_views is None:
            total_views = 0
        self.conn.commit()
        return total_views
    
    def get_dashboard_data_for_pdf(self):
        """ Returns the dashboard data needed for the PDF recap. """
        if not self.cursor:
            self.connect()
        data = {}
        data['total_users'] = self.get_user_amount()
        data['total_startups'] = self.get_startup_amount()
        data['last_month_views'] = self.get_dashboard_views(30)
        data['total_views'] = self.get_total_views()
        self.conn.commit()
        return data
    
    def get_total_funded(self):
        """ Returns the total funded money across all startups. """
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT SUM(funded_money) FROM {TABLE_STARTUP}")
        total_funded = self.cursor.fetchone()[0]
        if total_funded is None:
            total_funded = 0
        self.conn.commit()
        return total_funded

#endregion

#region Messages
    def get_messages_by_startup_id(self, startup_id):
        """ Returns messages associated with a specific startup ID. """
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"SELECT * FROM Message WHERE startup_id = ?", (startup_id,))
        rows = self.cursor.fetchall()
        messages = []
        for row in rows:
            user = self.get_user_by_id(row.sender_id)
            messages.append({
                "sender_id": row.sender_id,
                "id": row.id,
                "content": row.content,
                "send_at": row.send_at,
                "stars": row.stars,
                "startup_id": row.startup_id,
                "sender_name": user['name'] if user else "Unknown",
                "sender_role": user['role'] if user else "No role"
            })
        self.conn.commit()
        return messages
    
    def post_message(self, message : dict):
        """ Posts a new message to the database. """
        if not self.cursor:
            self.connect()
        self.cursor.execute(f"""
            INSERT INTO {TABLE_MESSAGE} (sender_id, content, send_at, stars, startup_id)
            VALUES (?, ?, ?, ?, ?)
            """, (
            message['sender_id'],
            message['content'],
            datetime.now().strftime('%Y%m%d'),
            message.get('stars', None),
            message['startup_id']
            ))
        self.conn.commit()