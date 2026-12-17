geo $wavacity_startup {
  # Google appends the client and frontend addresses to X-Forwarded-For.
  proxy 35.191.0.0/16;
  proxy 130.211.0.0/22;
  proxy 2600:2d00:1:1::/64;
  proxy 34.111.9.130;
  proxy_recursive;

  default auto;
  206.167.190.0/24 manual;
}

server {
    if ($host = www.wavacity.com) {
        return 301 https://$host$request_uri;
    } # managed by Certbot

  listen 80;
  server_name www.wavacity.com;
  rewrite ^ $scheme://wavacity.com$request_uri? permanent;
}

server {
  listen 443 ssl http2;
  server_name www.wavacity.com;
  rewrite ^ $scheme://wavacity.com$request_uri? permanent;

  ssl_dhparam  /etc/nginx/ssl/dhparam.pem;

}

server {
  server_name wavacity.com;

  root /home/dj-app/wavacity.com;

  add_header Strict-Transport-Security max-age=63072000;
  add_header Cross-Origin-Opener-Policy same-origin;
  add_header Cross-Origin-Embedder-Policy require-corp;
  add_header Referrer-Policy strict-origin-when-cross-origin;
  add_header X-Frame-Options DENY;
  add_header X-Content-Type-Options nosniff;
  add_header X-XSS-Protection "1; mode=block";
  add_header Content-Security-Policy "default-src 'none'; script-src 'self' 'unsafe-inline' 'unsafe-eval'; child-src 'self'; style-src 'self'; img-src 'self' data:; font-src 'self'; connect-src 'self' https://crash.transitions.dj/ https://api.amplitude.com/ https://www.google-analytics.com/; frame-ancestors 'none'" always;

  location = /manual.html {
    rewrite ^ /support.html permanent;
  }

  location = /startup-mode {
    default_type text/plain;
    add_header Cache-Control "private, no-store" always;
    return 200 $wavacity_startup;
  }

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

  charset UTF-8;

  brotli_static on;
  gzip_static on;
  gzip_vary on;

  listen 443 ssl http2; # managed by Certbot

  ssl_dhparam  /etc/nginx/ssl/dhparam.pem;



    ssl_certificate /etc/letsencrypt/live/wavacity.com/fullchain.pem; # managed by Certbot
    ssl_certificate_key /etc/letsencrypt/live/wavacity.com/privkey.pem; # managed by Certbot
}

server {
    if ($host = wavacity.com) {
        return 301 https://$host$request_uri;
    } # managed by Certbot

  listen 80;
  server_name wavacity.com;
    return 404; # managed by Certbot
}
