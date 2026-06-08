# ============================================
# 俄罗斯方块游戏 Dockerfile
# 多阶段构建：Emscripten 编译 + nginx 托管
# 支持 ARM64 (Apple Silicon) 和 AMD64 (Intel/AMD)
# ============================================

# ============================================
# Stage 1: 编译阶段
# 使用 Emscripten SDK 将 C++ 编译为 WebAssembly
# ============================================
FROM --platform=$BUILDPLATFORM emscripten/emsdk:3.1.51 AS builder

# 设置工作目录
WORKDIR /app

# 复制构建配置
COPY CMakeLists.txt ./
COPY shell.html ./

# 复制源代码
COPY src/ ./src/

# 创建构建目录并编译
# 注意：emcmake 会自动设置 Emscripten 工具链
RUN mkdir -p build && cd build && \
    echo "=== Starting Emscripten Build ===" && \
    emcmake cmake .. \
        -DCMAKE_BUILD_TYPE=Release \
        -DUSE_SDL_TTF=OFF \
        -DBUILD_DEBUG=OFF && \
    echo "=== CMake Configuration Complete ===" && \
    emmake make -j$(nproc) VERBOSE=1 && \
    echo "=== Build Complete ===" && \
    ls -la && \
    echo "=== Build artifacts ready ==="

# 验证构建产物
RUN test -f /app/build/tetris.html && \
    test -f /app/build/tetris.js && \
    test -f /app/build/tetris.wasm && \
    echo "All build artifacts verified!"

# ============================================
# Stage 2: 运行阶段
# 使用轻量级 nginx Alpine 镜像托管静态文件
# ============================================
FROM nginx:alpine AS runtime

# 添加元数据标签
LABEL maintainer="Tetris Game"
LABEL description="Classic Tetris game built with C++/SDL2/WebAssembly"
LABEL version="1.0.0"

# 移除默认 nginx 内容
RUN rm -rf /usr/share/nginx/html/*

# 复制编译产物
COPY --from=builder /app/build/tetris.html /usr/share/nginx/html/index.html
COPY --from=builder /app/build/tetris.js /usr/share/nginx/html/tetris.js
COPY --from=builder /app/build/tetris.wasm /usr/share/nginx/html/tetris.wasm

# 配置 nginx
# - 正确处理 WASM MIME 类型
# - 启用 gzip 压缩
# - 配置缓存策略
RUN cat > /etc/nginx/conf.d/default.conf << 'EOF'
server {
    listen 80;
    server_name localhost;
    root /usr/share/nginx/html;
    index index.html;

    # Gzip 压缩
    gzip on;
    gzip_vary on;
    gzip_min_length 1024;
    gzip_proxied any;
    gzip_types text/plain text/css text/javascript application/javascript application/wasm;

    # 主页面
    location / {
        try_files $uri $uri/ /index.html;
        add_header Cache-Control "no-cache";
    }

    # WebAssembly 文件
    location ~* \.wasm$ {
        types { application/wasm wasm; }
        add_header Content-Type application/wasm;
        add_header Cache-Control "public, max-age=31536000, immutable";
    }

    # JavaScript 文件
    location ~* \.js$ {
        types { application/javascript js; }
        add_header Cache-Control "public, max-age=31536000, immutable";
    }

    # 静态资源
    location ~* \.(css|png|jpg|jpeg|gif|ico|svg|woff|woff2|ttf|eot)$ {
        expires 1y;
        add_header Cache-Control "public, immutable";
    }

    # 安全头
    add_header X-Frame-Options "SAMEORIGIN" always;
    add_header X-Content-Type-Options "nosniff" always;
    add_header X-XSS-Protection "1; mode=block" always;
}
EOF

# 创建非 root 用户运行 nginx (安全最佳实践)
RUN chown -R nginx:nginx /usr/share/nginx/html && \
    chown -R nginx:nginx /var/cache/nginx && \
    chown -R nginx:nginx /var/log/nginx && \
    touch /var/run/nginx.pid && \
    chown -R nginx:nginx /var/run/nginx.pid

# 暴露端口
EXPOSE 80

# 健康检查
HEALTHCHECK --interval=30s --timeout=3s --start-period=5s --retries=3 \
    CMD wget --no-verbose --tries=1 --spider http://localhost/ || exit 1

# 启动 nginx (前台运行)
CMD ["nginx", "-g", "daemon off;"]
