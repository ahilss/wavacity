server {
  server_name beta.wavacity.com;

  root /home/dj-app/beta.wavacity.com;

  add_header Strict-Transport-Security max-age=63072000;
  add_header Cross-Origin-Opener-Policy same-origin;
  add_header Cross-Origin-Embedder-Policy require-corp;
  add_header Referrer-Policy strict-origin-when-cross-origin;
  add_header X-Frame-Options DENY;
  add_header X-Content-Type-Options nosniff;
  add_header X-XSS-Protection "1; mode=block";
  add_header Content-Security-Policy "default-src 'none'; script-src 'self' 'unsafe-inline' 'unsafe-eval'; child-src 'self'; style-src 'self'; img-src 'self' data:; font-src 'self'; connect-src 'self' https://crash.transitions.dj/ https://api.amplitude.com/ https://www.google-analytics.com/; frame-ancestors 'none'" always;

  location / {
    index wavacity.html;
    expires 1h;
  }

  location ~* \.html$ {
    expires 1h;
  }

  location /fonts {
    expires 1y;
  }

  location ~* \.(css|js|wasm)$ {
    expires 30d;
  }

  location ~* \.(png|ico|data|mem)$ {
    expires 7d;
  }

  brotli_static on;
  gzip_static on;
  gzip_vary on;

  location ~* \.(css|js|png|ico|mem|wasm)$ {
    root /home/dj-app/beta.wavacity.com;
    expires 7d;
    add_header Cache-Control "public";
    add_header Cross-Origin-Opener-Policy same-origin;
    add_header Cross-Origin-Embedder-Policy require-corp;
  }

  charset UTF-8;


    listen 443 ssl; # managed by Certbot


    ssl_certificate /etc/letsencrypt/live/beta.wavacity.com/fullchain.pem; # managed by Certbot
    ssl_certificate_key /etc/letsencrypt/live/beta.wavacity.com/privkey.pem; # managed by Certbot
}

server {
    if ($host = beta.wavacity.com) {
        return 301 https://$host$request_uri;
    } # managed by Certbot


  server_name beta.wavacity.com;
    listen 80;
    return 404; # managed by Certbot


}
