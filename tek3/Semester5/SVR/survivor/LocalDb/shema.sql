-- DROP SCHEMA dbo;

CREATE SCHEMA dbo;
-- GitDin.dbo.Contact definition

-- Drop table

-- DROP TABLE GitDin.dbo.Contact;

CREATE TABLE Contact (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	email text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	[role] text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Contact_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Event definition

-- Drop table

-- DROP TABLE GitDin.dbo.Event;

CREATE TABLE Event (
	id uniqueidentifier NOT NULL,
	title text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	description text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	[type] text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	location text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	start_date datetime NULL,
	end_date datetime NULL,
	CONSTRAINT Event_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Founder definition

-- Drop table

-- DROP TABLE GitDin.dbo.Founder;

CREATE TABLE Founder (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	bio text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	email text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	profile_image_url text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Founder_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Images definition

-- Drop table

-- DROP TABLE GitDin.dbo.Images;

CREATE TABLE Images (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	image_type text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	[image] varbinary(1) NULL,
	CONSTRAINT Images_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Link definition

-- Drop table

-- DROP TABLE GitDin.dbo.Link;

CREATE TABLE Link (
	id uniqueidentifier NOT NULL,
	link text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Link_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Location definition

-- Drop table

-- DROP TABLE GitDin.dbo.Location;

CREATE TABLE Location (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Location_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Maturity definition

-- Drop table

-- DROP TABLE GitDin.dbo.Maturity;

CREATE TABLE Maturity (
	id uniqueidentifier NOT NULL,
	status text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Maturity_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Sector definition

-- Drop table

-- DROP TABLE GitDin.dbo.Sector;

CREATE TABLE Sector (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Sector_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Tag definition

-- Drop table

-- DROP TABLE GitDin.dbo.Tag;

CREATE TABLE Tag (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	CONSTRAINT Tag_PK PRIMARY KEY (id)
);


-- GitDin.dbo.UserAccount definition

-- Drop table

-- DROP TABLE GitDin.dbo.UserAccount;

CREATE TABLE UserAccount (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	password text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	email text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	[role] text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT UserAccount_PK PRIMARY KEY (id)
);


-- GitDin.dbo.Message definition

-- Drop table

-- DROP TABLE GitDin.dbo.Message;

CREATE TABLE Message (
	id uniqueidentifier NOT NULL,
	sender_id uniqueidentifier NULL,
	receiver_id uniqueidentifier NULL,
	content text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	sent_at datetime NULL,
	CONSTRAINT Message_PK PRIMARY KEY (id),
	CONSTRAINT FK_Message_Receiver FOREIGN KEY (receiver_id) REFERENCES UserAccount(id),
	CONSTRAINT FK_Message_Sender FOREIGN KEY (sender_id) REFERENCES UserAccount(id)
);


-- GitDin.dbo.Project definition

-- Drop table

-- DROP TABLE GitDin.dbo.Project;

CREATE TABLE Project (
	id uniqueidentifier NOT NULL,
	name text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	description text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	status text COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
	start_date date NULL,
	end_date date NULL,
	created_at datetime NULL,
	updated_at datetime NULL,
	location_id uniqueidentifier NULL,
	sector_id uniqueidentifier NULL,
	maturity_id uniqueidentifier NULL,
	CONSTRAINT Project_PK PRIMARY KEY (id),
	CONSTRAINT FK_Project_Location FOREIGN KEY (location_id) REFERENCES Location(id),
	CONSTRAINT FK_Project_Maturity FOREIGN KEY (maturity_id) REFERENCES Maturity(id),
	CONSTRAINT FK_Project_Sector FOREIGN KEY (sector_id) REFERENCES Sector(id)
);


-- GitDin.dbo.ProjectContact definition

-- Drop table

-- DROP TABLE GitDin.dbo.ProjectContact;

CREATE TABLE ProjectContact (
	id uniqueidentifier NOT NULL,
	contact_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT ProjectContact_PK PRIMARY KEY (id),
	CONSTRAINT FK_ProjectContact_Contact FOREIGN KEY (contact_id) REFERENCES Contact(id),
	CONSTRAINT FK_ProjectContact_Project FOREIGN KEY (project_id) REFERENCES Project(id)
);


-- GitDin.dbo.ProjectEvent definition

-- Drop table

-- DROP TABLE GitDin.dbo.ProjectEvent;

CREATE TABLE ProjectEvent (
	id uniqueidentifier NOT NULL,
	project_id uniqueidentifier NULL,
	event_id uniqueidentifier NULL,
	CONSTRAINT ProjectEvent_PK PRIMARY KEY (id),
	CONSTRAINT FK_ProjectEvent_Event FOREIGN KEY (event_id) REFERENCES Event(id),
	CONSTRAINT FK_ProjectEvent_Project FOREIGN KEY (project_id) REFERENCES Project(id)
);


-- GitDin.dbo.ProjectImages definition

-- Drop table

-- DROP TABLE GitDin.dbo.ProjectImages;

CREATE TABLE ProjectImages (
	id uniqueidentifier NOT NULL,
	image_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT ProjectImages_PK PRIMARY KEY (id),
	CONSTRAINT FK_ProjectImages_Image FOREIGN KEY (image_id) REFERENCES Images(id),
	CONSTRAINT FK_ProjectImages_Project FOREIGN KEY (project_id) REFERENCES Project(id)
);


-- GitDin.dbo.ProjectLink definition

-- Drop table

-- DROP TABLE GitDin.dbo.ProjectLink;

CREATE TABLE ProjectLink (
	id uniqueidentifier NOT NULL,
	link_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT ProjectLink_PK PRIMARY KEY (id),
	CONSTRAINT FK_ProjectLink_Link FOREIGN KEY (link_id) REFERENCES Link(id),
	CONSTRAINT FK_ProjectLink_Project FOREIGN KEY (project_id) REFERENCES Project(id)
);


-- GitDin.dbo.ProjectTag definition

-- Drop table

-- DROP TABLE GitDin.dbo.ProjectTag;

CREATE TABLE ProjectTag (
	id uniqueidentifier NOT NULL,
	tag_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT ProjectTag_PK PRIMARY KEY (id),
	CONSTRAINT FK_ProjectTag_Project FOREIGN KEY (project_id) REFERENCES Project(id),
	CONSTRAINT FK_ProjectTag_Tag FOREIGN KEY (tag_id) REFERENCES Tag(id)
);


-- GitDin.dbo.UserProject definition

-- Drop table

-- DROP TABLE GitDin.dbo.UserProject;

CREATE TABLE UserProject (
	id uniqueidentifier NOT NULL,
	user_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT UserProject_PK PRIMARY KEY (id),
	CONSTRAINT FK_UserProject_Project FOREIGN KEY (project_id) REFERENCES Project(id),
	CONSTRAINT FK_UserProject_User FOREIGN KEY (user_id) REFERENCES UserAccount(id)
);


-- GitDin.dbo.LinkProjectFounder definition

-- Drop table

-- DROP TABLE GitDin.dbo.LinkProjectFounder;

CREATE TABLE LinkProjectFounder (
	id uniqueidentifier NOT NULL,
	founder_id uniqueidentifier NULL,
	project_id uniqueidentifier NULL,
	CONSTRAINT LinkProjectFounder_PK PRIMARY KEY (id),
	CONSTRAINT FK_LinkProjectFounder_Founder FOREIGN KEY (founder_id) REFERENCES Founder(id),
	CONSTRAINT FK_LinkProjectFounder_Project FOREIGN KEY (project_id) REFERENCES Project(id)
);