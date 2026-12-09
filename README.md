# docks_services
Confguration and Services that run at the docks on docks.pfadfinderei.de.
The Server docks.pfadfinderei.de provide several Services. 
The Services are configure in this Repo.

All Services are explained in the next part.

## wordpress

Wordpress is a Content Management System for hosting Homepages.
The System is based php, which is part of the container.
All actual content is stored in the directory wordpress, which is containing also HTML and files.
This directory is not tracked by git and will safed by general backups.

## pretix

Pretix a software for hosting ticket shops. We have using this Shop for a Registration of our LaPfiLa24. 
The Data of all container are stored on the filesystem and not a docker volume. 

The Pretix app image is built locally and is not automatically updated by Conti.

## Automatic Docker image updates

Conti checks running containers with the `autoupdate=true` label every night at 01:00 (Europe/Berlin).
Its Compose configuration is in `conti/compose.yml`. Mailcow is intentionally excluded.
Only services using registry images are labeled; the locally built Pretix app image is not.

## mailcow

Mailcow is a postfix stack for handle E-Mails, provides IMAP and Webmailer.
The Server is configure in 'mailcow.conf'.
The Stack is configure with the manual: https://mailcow.github.io/mailcow-dockerized-docs/i_u_m_install/

The Mailsever runs on the Domain 'mailcow.pfadfinderei.de'. This is not the E-Mail Address Domain.
The mail server configuration can be accessed at the Hostname mailcow.pfadfinderei.de.
On this Homepage the Maildomains can be configure. 
Every Maildomains needs a MX Record on 'mailcow.pfadfinderei.de'

## Veranstaltungsabrechnung (abrechnung.nds.pfadfinden.de)

Event billing application of the BdP LV Niedersachsen with hitobito integration.
The application itself is not part of this repository: it lives in the private repository
nds-pfadfinden/VeranstaltungsAbrechnung and is cloned to `/opt/veranstaltungsabrechnung`
(secrets in `.env.production` there, never in git). The full operating manual is `docs/betrieb.md` in that repository.

This repository only contains the systemd unit `systemd_services/abrechnung.service` and the nginx
configuration `nginx_conf/10_abrechnung.conf` with `nginx_conf/abrechnung-proxy.inc`.
The application listens on `127.0.0.1:8090` only; nginx terminates TLS.
Its images are built locally or pinned and are not labeled for Conti auto-updates; updates follow `docs/betrieb.md`.

## Pfaditag Linktree

For the Pfaditag we needed a Linktree.
Therefore a Simple HTML Website is located here. 
In the folder ```./pfaditag24```you can find it. 
With the script install.sh the website can be installed or updated.

# Systemd File

All services are created as systemd services.
The systemd services start and stop the docker environments.  
The service files are located here under 'systemd_services'. To activate a service create a symlink to the appropriate file:

'''
ln -s -v /opt/docks_services/systemd_services/<service>.service /etc/systemd/system/<service>.service
sudo systemctl daemon-reload
'''

# Nginx configs

If nginx configuration is required for the services in the docks, they are defined in nginx_conf.
`/etc/nginx/nginx.conf` includes `/opt/docks_services/nginx_conf/*.conf` directly, so a new `<name>.conf` is active after `git pull` and a reload:

'''
sudo nginx -t && sudo systemctl reload nginx
'''

Do not additionally link these files into `sites-available`/`sites-enabled`: nginx would load them twice.
Files with another extension (e.g. `*.inc`) are not loaded automatically and can be used with `include`.
When certbot adds HTTPS (`sudo certbot --nginx -d <domain>`), it edits the file here; commit that change.
