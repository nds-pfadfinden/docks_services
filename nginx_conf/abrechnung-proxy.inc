proxy_pass http://127.0.0.1:8090;
proxy_set_header Host              $host;
proxy_set_header X-Forwarded-For   $proxy_add_x_forwarded_for;
proxy_set_header X-Forwarded-Proto https;
proxy_set_header X-Real-IP         $remote_addr;
proxy_read_timeout 120s;
# Nach der Anmeldung über meinBdP liegt das ID-Token im Sitzungs-Cookie; die Antwort-Header
# sind dann größer als der Standardpuffer (4 KB) → sonst 502 „upstream sent too big header“.
proxy_buffer_size       16k;
proxy_buffers           8 16k;
proxy_busy_buffers_size 32k;
