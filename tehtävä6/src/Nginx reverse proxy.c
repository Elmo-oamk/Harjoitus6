server {
    listen 80;
    server_name 86.50.23.95;  

    # Muut LEMP-sivut
    location / {
        try_files $uri $uri/ =404;
    }

    # Kubernetes-sovellus /kube-polussa
    location /kube/ {
        proxy_set_header Host $host;
        proxy_set_header X-Real-IP $remote_addr;
        proxy_set_header X-Forwarded-Proto $scheme;
        proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;

        # Jos haluat poistaa /kube-prefixin:
        # rewrite ^/kube/(.*)$ /$1 break;

        proxy_pass http://127.0.0.1:30080/;
    }
}
