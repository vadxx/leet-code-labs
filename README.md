## Isolated infrastructure for leet-code passing

```bash
# Using my devbox container:
# https://github.com/vadxx/devbox

docker compose up -d
docker compose exec leet sh -c "./sync.sh && ./run.sh"
docker compose down
```
