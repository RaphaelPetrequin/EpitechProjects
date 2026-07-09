# DEPLOYMENT - Production Deployment Guide

## Pre-Deployment Checklist

Before deploying to production, verify:

- [ ] SETUP.md completed successfully
- [ ] All vault credentials are set
- [ ] SSH access verified to target servers
- [ ] Inventory configured correctly

## Deployment

Deploy everything: provision servers, install Docker, deploy Jenkins, configure Ansible.

```bash
./scripts/run_deployment.sh
```

This runs all roles:  
1. `provision` - Install prerequisites (Docker, tools)  
2. `deploy` - Deploy services  
3. `jenkins` - Configure Jenkins  
4. `finalize` - Post-deployment verification  


### Services Access

Jenkins access:

```
URL: http://<server-ip>:8080
Username: Admin
Password: (from vault_jenkins_admin_password)
```
